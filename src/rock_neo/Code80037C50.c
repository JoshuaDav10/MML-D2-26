#include "common.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Starts a map block collapsing instead of bursting at once: pushes the grid cell at the block's
   position (x cell in the low byte, z cell in the high byte) for Map_collapse_run to work through. */
void Map_collapse_start(u16 block) {
    typedef struct { s16 x, y, z, pad; s32 pad2; } Rec_80037C50;
    extern Rec_80037C50 STAGE_IDX_LOAD_ADDRESS[];
    extern u16 Map_collapse_stack[];
    extern u16 Map_collapse_count;
    s32 n;
    s32 v;

    if (block < 0x800) {
        Map_collapse_stack[Map_collapse_count] = (((STAGE_IDX_LOAD_ADDRESS[block].x + 0x8000) >> 9) - *(u8 *)0x1F800040) +
            ((((STAGE_IDX_LOAD_ADDRESS[block].z + 0x8000) >> 9) - *(u8 *)0x1F800041) << 8);
        Map_collapse_count++;
    }
}

/* Handles the cell on top of the collapse stack. If its block still has life: pushes the 8 cells
   around it that hold the same block, then bursts the block. If not: pops the cell and pushes the
   side-by-side cells holding another live block whose model has the same second word. */
void Map_collapse_cell(u16 cell) {
    typedef struct { u16 life; u16 pad[5]; } Life_80037CD8;
    typedef struct { u16 *info; s32 pad[2]; } Ref_80037CD8;
    extern Ref_80037CD8 Map_block_models[];
    extern s8 Map_collapse_around_x_tbl[];
    extern s8 Map_collapse_around_z_tbl[];
    extern s8 Map_collapse_side_x_tbl[];
    extern s8 Map_collapse_side_z_tbl[];
    extern u16 Map_collapse_stack[];
    extern u16 Map_collapse_count;
    extern Life_80037CD8 Map_block_life[];
    s32 n;
    void Map_break_burst();
    u32 cellX;
    u32 cellZ;
    u32 x;
    u32 z;
    u32 i;
    s32 neighbour;
    u16 block;
    u8 unused[8];

    cellZ = cell >> 8;
    cellX = cell & 0xFF;
    block = *(u16 *)(*(s16 **)0x1F800048 + cellX + cellZ * *(u16 *)0x1F800044);
    i = 0;
    if (Map_block_life[block].life & 0xFFF) {
        for (; i < 8; i++) {
            x = cellX + Map_collapse_around_x_tbl[i];
            z = cellZ + Map_collapse_around_z_tbl[i];
            if (x < *(u16 *)0x1F800044 && z < *(u16 *)0x1F800046) {
                neighbour = *(*(s16 **)0x1F800048 + x + z * *(u16 *)0x1F800044);
                if ((u32)(neighbour - 1) < 0x7FF && neighbour == block) {
                    Map_collapse_stack[Map_collapse_count] = x + (z << 8);
                    Map_collapse_count++;
                }
            }
        }
        Map_break_burst(block);
    } else {
        Map_collapse_count--;
        for (; i < 4; i++) {
            x = cellX + Map_collapse_side_x_tbl[i];
            z = cellZ + Map_collapse_side_z_tbl[i];
            if (x < *(u16 *)0x1F800044 && z < *(u16 *)0x1F800046) {
                neighbour = *(*(s16 **)0x1F800048 + x + z * *(u16 *)0x1F800044);
                if ((u32)(neighbour - 1) < 0x7FF && neighbour != block &&
                    Map_block_models[neighbour].info[1] == Map_block_models[block].info[1] &&
                    (Map_block_life[neighbour].life & 0xFFF)) {
                    Map_collapse_stack[Map_collapse_count] = x + (z << 8);
                    Map_collapse_count++;
                }
            }
        }
    }
}

/* Spreads the map collapse until the cell stack is empty, all in one call. Called once a frame from
   the game loop. */
void Map_collapse_run(void) {
    extern u16 Map_collapse_stack_top[];
    extern u16 Map_collapse_count;
    void Map_collapse_cell(u16);

    while (Map_collapse_count != 0) {
        Map_collapse_cell(Map_collapse_stack_top[Map_collapse_count]);
    }
}

/* Builds the view from a camera `distance` away from `target`, looking at it along `angle`
   (heading) and `pitch`. Writes the view matrix and camera position to the scratchpad, the position
   also to Camera_eye_x (the one before goes to Camera_eye_prev), and keeps its four arguments in
   Camera_last_target onward. */
void Camera_orbit_build(s32 *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vec_80037FB4;
    typedef struct { s32 m[8]; } Mat_80037FB4;
    typedef struct { s32 x, y, z; } Pos_80037FB4;
    extern Vec_80037FB4 Camera_last_target;
    extern s32 Camera_last_distance;
    extern s32 Camera_last_angle;
    extern s32 Camera_last_pitch;
    extern s16 Camera_rot[];
    extern s16 Camera_rot_y;
    extern s16 Camera_rot_z;
    extern s32 Camera_eye_x;
    extern s32 Camera_eye_y;
    extern s32 Camera_eye_z;
    extern Vec_80037FB4 Camera_eye_prev;
    void RotMatrixYXZ();
    void TransposeMatrix();
    void ApplyMatrixLV();
    s32 rsin();
    s32 rcos();
    Vec_80037FB4 vec;
    s32 scaled;

    Camera_last_target = *(Vec_80037FB4 *)target;
    Camera_rot[0] = -pitch & 0xFFF;
    Camera_last_distance = distance;
    Camera_last_angle = angle;
    Camera_last_pitch = pitch;
    Camera_rot_y = angle & 0xFFF;
    Camera_rot_z = 0;
    RotMatrixYXZ(Camera_rot, 0x1F8000C0);
    TransposeMatrix(0x1F8000C0, 0x1F8000E0);
    scaled = distance << *(u8 *)0x1F800074;
    vec.x = (-target[0] << *(u8 *)0x1F800074) + ((((scaled * rsin(angle)) >> 12) * rcos(pitch)) >> 12);
    vec.y = (-target[1] << *(u8 *)0x1F800074) + ((scaled * rsin(pitch)) >> 12);
    vec.z = (-target[2] << *(u8 *)0x1F800074) + ((((scaled * rcos(angle)) >> 12) * rcos(pitch)) >> 12);
    ApplyMatrixLV(0x1F8000E0, &vec, 0x1F8000F4);
    *(Mat_80037FB4 *)0x1F800008 = *(Mat_80037FB4 *)0x1F8000E0;
    vec.x = ((((distance * rsin(angle)) >> 12) * rcos(pitch)) >> 12) - target[0];
    vec.y = ((distance * rsin(pitch)) >> 12) - target[1];
    vec.z = ((((distance * rcos(angle)) >> 12) * rcos(pitch)) >> 12) - target[2];
    Camera_eye_prev = *(Vec_80037FB4 *)&Camera_eye_x;
    Camera_eye_x = *(s16 *)0x1F800028 = -vec.x;
    Camera_eye_y = *(s16 *)0x1F80002A = -vec.y;
    Camera_eye_z = *(s16 *)0x1F80002C = -vec.z;
    ApplyMatrixLV(0x1F8000E0, &vec, &vec);
    *(s32 *)0x1F800030 = vec.x;
    *(s32 *)0x1F800034 = vec.y;
    *(s32 *)0x1F800038 = vec.z;
}

/* Makes `target` the camera's target and builds the view looking at it from the given distance,
   angle and pitch. The camera record's own distance and angles are not changed. */
void Camera_orbit_set(s32 *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vec_80038324;
    extern Vec_80038324 Camera_target;
    void Camera_orbit_build();

    Camera_target = *(Vec_80038324 *)target;
    Camera_orbit_build(target, distance, angle, pitch);
}

/* Puts the camera at `from`, or close to it, looking at `target`: works out the distance over the
   ground, the heading and the pitch, and builds the view. `target` becomes the camera's target. */
void Camera_look_from(s32 *target, s32 *from) {
    typedef struct { s32 x, y, z, pad; } Vec_80038370;
    extern Vec_80038370 Camera_target;
    s32 SquareRoot0();
    s32 ratan2();
    void Camera_orbit_build();
    u8 unused[0x60];
    s32 dx;
    s32 dz;
    s32 sq;
    s32 distance;
    s32 angle;

    Camera_target = *(Vec_80038370 *)target;
    dx = target[0] - from[0];
    dz = target[2] - from[2];
    sq = dx * dx + dz * dz;
    distance = SquareRoot0(sq);
    if (distance != 0) {
        distance = (sq / distance + distance) >> 1;
    }
    angle = ratan2(from[0] - target[0], from[2] - target[2]) + 0x800;
    Camera_orbit_build(target, distance, angle, -ratan2(from[1] - target[1], distance));
}

/* The same as Camera_look_from(target, from). Its own store of the camera target is one that
   Camera_look_from makes again. The scripted camera uses it when it has a look-at point. */
void Camera_look_from_set(void *target, void *from) {
    typedef struct { s32 x, y, z, pad; } Vector_800384A4;
    extern Vector_800384A4 Camera_target;
    void Camera_look_from();

    Camera_target = *(Vector_800384A4 *)target;
    Camera_look_from(target, from);
}

/* Builds the view for a camera standing at `position` and turned by `angle` (heading) and `pitch`,
   without moving the camera's target. Nothing found calls it. */
void Camera_pos_build(void *position, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vec_800384F0;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800384F0;
    extern s16 Camera_rot[];
    extern s32 Camera_eye_x;
    extern s32 Camera_eye_y;
    extern s32 Camera_eye_z;
    void RotMatrixYXZ();
    void TransposeMatrix();
    void ApplyMatrixLV();
    Vec_800384F0 offset;
    s32 x, y, z;

    Camera_rot[0] = -pitch & 0xFFF;
    Camera_rot[1] = angle & 0xFFF;
    Camera_rot[2] = 0;
    RotMatrixYXZ(Camera_rot, (Matrix_800384F0 *)0x1F8000C0);
    TransposeMatrix((Matrix_800384F0 *)0x1F8000C0, (Matrix_800384F0 *)0x1F8000E0);
    offset.x = -((Vec_800384F0 *)position)->x;
    offset.y = -((Vec_800384F0 *)position)->y;
    offset.z = -((Vec_800384F0 *)position)->z;
    ApplyMatrixLV((Matrix_800384F0 *)0x1F8000E0, &offset, (s32 *)0x1F8000F4);
    x = -offset.x;
    y = -offset.y;
    z = -offset.z;
    *(s16 *)0x1F800028 = x;
    *(s16 *)0x1F80002A = y;
    *(s16 *)0x1F80002C = z;
    *(Matrix_800384F0 *)0x1F800008 = *(Matrix_800384F0 *)0x1F8000E0;
    Camera_eye_x = (s16)x;
    Camera_eye_y = (s16)y;
    Camera_eye_z = (s16)z;
}

/* Sets up the game camera before play starts or resumes (two routines of game.c): clears the camera record, puts its targets on
   the player at distance 0x200, pitch 0x30, angle 0, resets the tuning globals, builds the view and
   queues command Camera_command_init (follow normally). */
void Camera_init(void) {
    typedef struct { s32 x, y, z, pad; } Vector_80038648;
    typedef struct {
        u8 active;          /* 00 */
        u8 lock;            /* 01 */
        u8 mixWeight;
        u8 mixBias;
        u8 gameCamera;
        u8 follow;
        u8 zoomStep;        /* 06 */
        u8 jolt;            /* 07 */
        u8 aim;            /* 08 */
        s8 blendStep;        /* 09 */
        s8 blend;           /* 0A */
        u8 padB;
        s32 distance;       /* 0C */
        s32 angle;          /* 10 */
        s32 pitch;          /* 14 */
        s32 addDistance, addAngle, addPitch;
        s32 oldDistance;    /* 24 */
        s32 oldAngle;       /* 28 */
        s32 oldPitch;       /* 2C */
        s32 unk30, unk34, unk38;
        s32 newDistance;    /* 3C */
        s32 newAngle;       /* 40 */
        s32 newPitch;       /* 44 */
        Vector_80038648 target;  /* 48 */
        s32 unk58;
        s32 height;         /* 5C */
        s32 unk60, unk64;
        Vector_80038648 oldTarget; /* 68 */
        s32 unk78, unk7C, unk80, unk84;
        Vector_80038648 newTarget; /* 88 */
    } Camera_80038648;
    typedef struct { u8 pad[0x14]; s16 x, y, z; } Player_80038648;
    extern Player_80038648 Player_work;
    extern Camera_80038648 Camera_work;
    extern s32 D_8009A598[];
    extern u8 Camera_command_init[];
    extern s32 Camera_eye_x;
    extern s32 Camera_eye_y;
    extern s32 Camera_eye_z;
    extern s32 Camera_turn_step;
    extern s32 Camera_follow_distance;
    extern s32 D_80097D30;
    extern s32 D_80097D34;
    extern s32 D_80097D38;
    extern s32 D_80097D3C;
    extern s32 D_80097D40;
    extern s32 D_80097D44;
    extern s32 Camera_blocked_timer;
    extern s32 Camera_zoom_moving;
    extern s32 Camera_zoom_frames_left;
    extern s32 Camera_zoom_distance;
    extern s32 Camera_follow_frames;
    extern s32 Camera_zoom_step_last;
    extern s32 Camera_shot_saved_active;
    extern s32 Camera_shot_saved_number;
    extern s32 Camera_last_target;
    extern s32 Camera_last_target_y;
    extern s32 Camera_last_target_z;
    extern s32 Camera_last_distance;
    extern s32 Camera_last_angle;
    extern s32 Camera_last_pitch;
    extern s32 Camera_player_turn;
    extern s32 D_80098698;

    void func_800177CC();
    void Camera_orbit_build();
    void Camera_command_set();
    void Camera_distance_reset();
    s32 *slot;
    s32 i;
    s32 x, y, z;
    Camera_80038648 *camera = &Camera_work;

    func_800177CC(camera, (u8 *)camera + 0xE0);
    camera->active = 1;
    x = Player_work.x;
    y = Player_work.y;
    z = Player_work.z;
    Camera_work.distance = Camera_work.oldDistance = Camera_work.newDistance = 0x200;
    Camera_work.pitch = Camera_work.oldPitch = Camera_work.newPitch = 0x30;
    Camera_work.height = 0x96;
    Camera_work.lock = 0;
    Camera_work.mixWeight = 0;
    Camera_work.mixBias = 0;
    *(s32 *)&Camera_work.gameCamera = 0;
    *(s32 *)&Camera_work.aim = 0;
    Camera_work.addDistance = 0;
    Camera_work.addPitch = 0;
    Camera_work.addAngle = 0;
    Camera_work.newAngle = 0;
    Camera_work.oldAngle = 0;
    Camera_work.angle = 0;
    *(s32 *)((u8 *)camera + 0xE0) = 0;
    Camera_eye_x = Camera_work.target.x = Camera_work.oldTarget.x = Camera_work.newTarget.x = x;
    Camera_eye_y = Camera_work.target.y = Camera_work.oldTarget.y = Camera_work.newTarget.y = y;
    Camera_eye_z = Camera_work.target.z = Camera_work.oldTarget.z = Camera_work.newTarget.z = z;
    Camera_work.follow = 0;
    Camera_work.zoomStep = 0;
    Camera_work.jolt = 0;
    Camera_work.gameCamera = 1;
    Camera_work.blend = -1;
    Camera_follow_frames = 0;
    Camera_zoom_step_last = 0;
    Camera_shot_saved_active = 0;
    Camera_shot_saved_number = 0;
    Camera_last_target_z = 0;
    Camera_last_target_y = 0;
    Camera_last_target = 0;
    Camera_last_pitch = 0;
    Camera_last_angle = 0;
    Camera_last_distance = 0;
    Camera_player_turn = 0;
    Camera_turn_step = 0;
    i = 15;
    slot = D_8009A598;
    for (; i >= 0; i--) {
        *slot-- = 0;
    }
    D_80098698 = 0;
    Camera_follow_distance = 0x200;
    D_80097D30 = 0x30;
    D_80097D34 = 0x200;
    D_80097D38 = 0x300;
    D_80097D3C = 10;
    D_80097D40 = 20;
    D_80097D44 = 3;
    Camera_blocked_timer = 60;
    Camera_zoom_moving = 1;
    Camera_zoom_frames_left = 1;
    Camera_zoom_distance = 1200;
    Camera_orbit_build(&camera->target, camera->distance, camera->angle, camera->pitch);
    Camera_command_set(Camera_command_init);
    Camera_distance_reset();
}

/* Runs the camera for one frame. Takes a queued command, then: the scripted camera if the game
   camera is off (Camera_mode), the far zoom if zoomStep is set, else moves the view as `follow` says
   (0: finish a move in progress or trail the player) and builds it, mixed with the second view if
   mixWeight is set. */
void Camera_run(void) {
    typedef struct { s32 x, y, z, pad; } Vec_80038894;
    typedef struct { s16 x, y, z, pad; } SVec_80038894;
    typedef struct {
        u8 pad0[0x14];
        s16 x, y, z, pad1A;
        u8 pad1C[0x10];
        s16 oldX, oldY, oldZ, pad32;
        u8 pad34[0x22];
        s16 angle;
        u8 pad58[0x5C];
        s16 turn;
        u8 padB6[0x397];
        s8 inside;
    } Player_80038894;
    typedef struct {
        u8 pad0;
        u8 lock, mixWeight, mixBias, gameCamera, follow, zoomStep, jolt, aim, blendStep;
        s8 blend;
        u8 padB;
        s32 distance, angle, pitch;
        s32 addDistance, addAngle, addPitch;
        s32 fromDist, fromAngle, fromPitch;
        s32 baseDist, baseAngle, basePitch;
        s32 toDist, toAngle, toPitch;
        Vec_80038894 target;
        Vec_80038894 offset;
        Vec_80038894 from;
        Vec_80038894 base;
        Vec_80038894 to;
        Vec_80038894 eye;
        u8 padA8[0x38];
        Player_80038894 *actor;
    } Camera_80038894;
    typedef struct { u8 paused; u8 pad[0x1F]; } Scene_80038894;
    extern Camera_80038894 Camera_work;
    extern u8 Camera_mode;
    extern u8 Camera_follow_mode;
    extern u8 Camera_zoom_step;
    extern Player_80038894 Player_work;
    extern Scene_80038894 Scene_work;
    extern u16 Pad2_pressed;
    extern s32 Camera_follow_frames;
    extern s32 Camera_zoom_step_last;
    extern s32 Camera_player_turn;
    extern s32 Camera_turn_step;
    extern s32 Camera_follow_distance;
    extern s32 Camera_blocked_timer;
    extern s32 Camera_command_turn_done;
    extern s32 Camera_map_hit;
    extern SVec_80038894 Camera_eye_probe;
    void Camera_command_run();
    void Sce_camera_apply();
    void Camera_zoom_run();
    void Camera_command_set();
    s32 Camera_angle_gap();
    s32 Camera_angle_follow();
    s32 Map_move_check();
    Camera_80038894 *camera = &Camera_work;
    Vec_80038894 point;
    Vec_80038894 unused; /* never used: only the stack frame shows it */
    s32 current;
    s32 goal;
    s32 step;
    s32 baseAngle;
    s32 viewAngle;
    s32 total;
    s32 mixWeight;
    s32 rest;
    s32 x, y;
    s32 distance, angle, pitch;

    Camera_command_run();
    if (Camera_mode != 1) {
        Sce_camera_apply();
        Camera_follow_frames = 0;
        return;
    }
    Camera_follow_frames++;
    if (Camera_zoom_step != 0) {
        Camera_zoom_run();
        Camera_zoom_step_last = Camera_zoom_step;
        return;
    }
    switch (Camera_follow_mode) {
    case 0:
        if (camera->blend >= 0) {
            if (Scene_work.paused == 0 &&
                (*(s32 *)&Player_work.x != *(s32 *)&Player_work.oldX || Player_work.z != Player_work.oldZ)) {
                camera->to.x = Player_work.x;
                camera->to.y = Player_work.y - camera->offset.y;
                camera->to.z = Player_work.z;
            }
            if (camera->blend != 0) {
                camera->blend += camera->blendStep;
                if (camera->blend < 0) {
                    camera->blend = 0;
                }
                mixWeight = camera->blend;
                camera->distance = (camera->fromDist * mixWeight + camera->toDist * (0x40 - mixWeight)) >> 6;
                camera->pitch = (camera->fromPitch * mixWeight + camera->toPitch * (0x40 - mixWeight)) >> 6;
                camera->target.y = (camera->from.y * mixWeight + camera->to.y * (0x40 - mixWeight)) >> 6;
                if (camera->aim == 3) {
                    camera->angle = Player_work.angle + 0x800;
                } else {
                    camera->angle = (camera->fromAngle * mixWeight + camera->toAngle * (0x40 - mixWeight)) >> 6;
                }
                camera->target.x = (camera->from.x * mixWeight + camera->to.x * (0x40 - mixWeight)) >> 6;
                camera->target.z = (camera->from.z * mixWeight + camera->to.z * (0x40 - mixWeight)) >> 6;
            } else {
                camera->blend = -1;
                camera->distance = camera->toDist;
                camera->pitch = camera->toPitch;
                camera->target.y = camera->to.y;
                if (camera->aim == 3) {
                    camera->angle = Player_work.angle + 0x800;
                } else {
                    camera->angle = camera->toAngle;
                }
                camera->target.x = camera->to.x;
                camera->target.z = camera->to.z;
                if (camera->lock == 2) {
                    camera->lock = 0;
                }
            }
        } else if (camera->lock == 0) {
            if (camera->aim == 3) {
                camera->angle = Player_work.angle + 0x800;
            } else {
                camera->target.x = Player_work.x;
                camera->target.y = Player_work.y - camera->offset.y;
                camera->target.z = Player_work.z;
                if (Camera_follow_frames == 1) {
                    camera->angle = Player_work.angle + 0x800;
                } else {
                    Camera_player_turn = __builtin_abs(Player_work.turn);
                    if (Camera_player_turn != 0) {
                        if (Camera_player_turn >= 0x48) {
                            Camera_turn_step += 6;
                            if (Camera_turn_step >= 0x48) {
                                Camera_turn_step = 0x48;
                            }
                        } else {
                            Camera_turn_step = Camera_player_turn * 7 / 8;
                        }
                    } else {
                        s32 behind = Camera_angle_gap(Player_work.angle + 0x800, camera->angle);

                        if (behind >= 0x200) {
                            Camera_turn_step = 0x80;
                        } else {
                            Camera_turn_step = behind / 4;
                            if (Camera_turn_step < 0x18) {
                                Camera_turn_step = 0x18;
                            }
                        }
                    }
                    camera->angle = Camera_angle_follow(Player_work.angle + 0x800, Camera_turn_step, 0x200);
                }
                if (Player_work.inside == 1) {
                    Camera_eye_probe.x = camera->eye.x;
                    Camera_eye_probe.y = camera->eye.y;
                    Camera_eye_probe.z = camera->eye.z;
                    if (Map_move_check(&Camera_eye_probe, &Camera_eye_probe, &Camera_map_hit, 0xFFFF) == 0) {
                        Camera_blocked_timer = 0x3C;
                        Camera_follow_distance += 0xA;
                    } else if (Camera_blocked_timer == 0) {
                        Camera_follow_distance -= 0xA;
                    } else {
                        Camera_blocked_timer--;
                    }
                } else if (Camera_blocked_timer == 0) {
                    Camera_follow_distance -= 0xA;
                } else {
                    Camera_blocked_timer--;
                }
                if (Camera_follow_distance > 0x300) {
                    Camera_follow_distance = 0x300;
                }
                if (Camera_follow_distance < 0x200) {
                    Camera_follow_distance = 0x200;
                }
                camera->distance = Camera_follow_distance;
            }
        }
        break;
    case 1:
        if (Pad2_pressed & 0x400) {
            camera->follow = 2;
        }
        break;
    case 2:
        if (Pad2_pressed & 0x400) {
            camera->follow = 3;
        }
        if (camera->actor != 0) {
            camera->target.x = camera->actor->x;
            camera->target.y = camera->actor->y - camera->offset.y;
            camera->target.z = camera->actor->z;
            camera->angle = camera->actor->angle + 0x800;
        }
        break;
    case 3:
        if (Pad2_pressed & 0x400) {
            camera->follow = 5;
            goto behind;
        } else if (camera->actor != 0) {
            camera->target.x = camera->actor->x;
            camera->target.y = camera->actor->y - camera->offset.y;
            camera->target.z = camera->actor->z;
        }
        break;
    case 4:
        current = camera->angle & 0xFFF;
        goal = (Player_work.angle + 0x800) & 0xFFF;
        if (current < goal) {
            s32 gap = goal - current;
            s32 wrapped;

            if (gap <= 0x60) {
                goto arrived;
            }
            wrapped = goal - 0x1000;
            if (gap < current - wrapped) {
                step = 0x60;
            } else {
                step = -0x60;
            }
        } else {
            s32 gap;
            s32 wrapped;

            if (current == goal) {
                goto arrived;
            }
            gap = current - goal;
            if (gap <= 0x60) {
                goto arrived;
            }
            wrapped = current - 0x1000;
            if (gap < goal - wrapped) {
                step = -0x60;
            } else {
                step = 0x60;
            }
        }
        goto turn;
    arrived:
        camera->angle = goal;
        Camera_command_set(&Camera_command_turn_done);
        goto follow;
    turn:
        camera->angle += step;
    follow:
        camera->target.x = Player_work.x;
        camera->target.y = Player_work.y - camera->offset.y;
        camera->target.z = Player_work.z;
        break;
    case 5:
    default:
        if (Pad2_pressed & 0x400) {
            camera->follow = 0;
        }
    behind:
        camera->target.x = Player_work.x;
        camera->target.y = Player_work.y - camera->offset.y;
        camera->target.z = Player_work.z;
        camera->angle = Player_work.angle + 0x800;
        break;
    case 6:
        break;
    }
    total = 0x100 - camera->mixBias;
    mixWeight = camera->mixWeight;
    rest = total - mixWeight;
    if (mixWeight != 0) {
        angle = camera->angle;
        baseAngle = camera->baseAngle;
        if (angle < baseAngle) {
            s32 gap = baseAngle - angle;
            s32 wrapped;
            s32 other;

            wrapped = baseAngle - 0x1000;
            other = angle - wrapped;
            if (other < gap) {
                angle += 0x1000;
            }
        } else {
            s32 gap = angle - baseAngle;
            s32 wrapped;
            s32 other;

            wrapped = angle - 0x1000;
            other = baseAngle - wrapped;
            if (other < gap) {
                angle = wrapped;
            }
        }
        x = (camera->base.x * rest + camera->target.x * mixWeight) / total;
        y = (camera->base.y * rest + camera->target.y * mixWeight) / total;
        distance = (camera->baseDist * rest + camera->distance * mixWeight) / total;
        viewAngle = (camera->baseAngle * rest + angle * mixWeight) / total;
        pitch = (camera->basePitch * rest + camera->pitch * mixWeight) / total;
        point.x = x;
        point.y = y;
        point.z = (camera->base.z * rest + camera->target.z * mixWeight) / total;
        Camera_orbit_build((s32 *)&point, distance, viewAngle, pitch);
    } else {
        camera->target.y -= camera->jolt;
        Camera_orbit_build((s32 *)&camera->target, camera->distance, camera->angle + camera->addAngle, camera->pitch + camera->addPitch);
        if (camera->jolt != 0) {
            if (camera->jolt < 10) {
                camera->jolt = 0;
            } else {
                camera->jolt -= 10;
            }
        }
    }
}

/* The camera while zoomStep is set: looks 0xD2 above the player from behind. A press of bit 0 of
   Pad_pressed switches between distance 1200 and 400, each reached over 16 frames; which button that
   is was not checked. */
void Camera_zoom_run(void) {
    typedef struct { u8 pad[0x14]; s16 x, y, z; u8 pad1A[0x3C]; s16 angle; } Player_800392CC;
    extern Player_800392CC Player_work;
    extern u8 Camera_work[];
    extern s32 Camera_distance;
    extern s32 Camera_angle;
    extern s32 Camera_target;
    extern s32 Camera_target_y;
    extern s32 Camera_target_z;
    extern s8 Camera_aim_state;
    extern u8 Camera_zoom_step;
    extern u16 Pad_pressed;
    extern s32 Camera_zoom_moving;
    extern s32 Camera_zoom_frames_left;
    extern s32 Camera_zoom_distance;
    void Camera_orbit_build();
    CAMERA_VIEW *camera = Camera_work;
    s32 framesLeft;

    Camera_target = Player_work.x;
    Camera_target_y = Player_work.y - 0xD2;
    Camera_target_z = Player_work.z;
    Camera_angle = Player_work.angle + 0x800;
    if (Camera_zoom_moving != 0) {
        framesLeft = --Camera_zoom_frames_left;
        if (framesLeft == 0) {
            Camera_zoom_moving = 0;
        }
        Camera_distance = (Camera_distance * framesLeft + Camera_zoom_distance * (16 - framesLeft)) >> 4;
    } else if (Pad_pressed & 1) {
        Camera_zoom_step++;
        if (Camera_zoom_step >= 3) {
            Camera_zoom_step = 1;
        }
        switch (Camera_zoom_step - 1) {
        case 0:
            Camera_zoom_distance = 1200;
            Camera_zoom_frames_left = 16;
            Camera_zoom_moving = 1;
            break;
        case 1:
            Camera_zoom_distance = 400;
            Camera_zoom_frames_left = 16;
            Camera_zoom_moving = 1;
            break;
        }
    }
    Camera_aim_state = 1;
    *(u32 *)&camera->target_y -= camera->jolt;
    Camera_orbit_build(&camera->target_x, camera->distance, camera->angle, camera->pitch);
    if (camera->jolt != 0) {
        if (camera->jolt < 10) {
            camera->jolt = 0;
        } else {
            camera->jolt -= 10;
        }
    }
}

RODATA_WORDS(D_80010B4C, "0x00000000");
