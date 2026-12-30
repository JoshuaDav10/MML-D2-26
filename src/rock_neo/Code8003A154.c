#include "common.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
/* Returns the camera's next angle as it turns toward `target`: at most `maxTurn` closer, the short way
   round. A gap over `maxGap` is cut to `maxGap` at once. 0x1000 is a full turn. */
s32 Camera_angle_follow(s32 target, s32 maxTurn, s32 maxGap) {
    extern s32 Camera_angle;
    s32 center = Camera_angle & 0xFFF;
    s32 diff;
    s32 other;
    s32 wrapped;

    target &= 0xFFF;
    if (target < center) {
        diff = center - target;
        {
            s32 low = center - 0x1000;

            other = target - low;
        }
        if (other < diff) {
            if (maxGap < other) {
                return target - maxGap;
            }
            if (target + 0x1000 < center + maxTurn) {
                return target;
            }
            return center + maxTurn;
        }
        if (maxGap < diff) {
            return target + maxGap;
        }
        if (center - maxTurn < target) {
            return target;
        }
        return center - maxTurn;
    }
    diff = target - center;
    wrapped = target - 0x1000;
    other = center - wrapped;
    if (other < diff) {
        if (maxGap < other) {
            return target + maxGap;
        }
        if (center - maxTurn < wrapped) {
            return target;
        }
        return center - maxTurn;
    }
    if (maxGap < diff) {
        return target - maxGap;
    }
    if (target < center + maxTurn) {
        return target;
    }
    return center + maxTurn;
}

/* Returns how far an angle is from the camera angle, the short way round (0 to 0x800). */
s32 Camera_angle_gap(s32 angle) {
    extern s32 Camera_angle;
    s32 center = Camera_angle & 0xFFF;
    s32 diff;
    s32 other;
    s32 wrapped;

    angle &= 0xFFF;
    if (angle < center) {
        diff = center - angle;
        wrapped = center - 0x1000;
        other = angle - wrapped;
    } else {
        diff = angle - center;
        wrapped = angle - 0x1000;
        other = center - wrapped;
    }
    if (other < diff) {
        return other;
    }
    return diff;
}

/* Like Camera_return, but the move starts from the last view drawn (Camera_last_target onward, rewritten each
   time Camera_orbit_build builds the view) instead of the game camera's own values. Used after a scripted
   camera: a blend from its last view back behind the player. */
void Camera_return_from_last(void) {
    typedef struct { s32 x, y, z, pad; } Vector_8003A264;
    typedef struct {
        u8 active;          /* 00 */
        u8 lock;            /* 01 */
        u8 unk2;
        u8 unk3;
        u8 unk4;
        u8 unk5;
        u8 zoomStep;        /* 06 */
        u8 drop;            /* 07 */
        u8 mode;            /* 08 */
        s8 modeStep;        /* 09 */
        s8 blend;           /* 0A */
        u8 padB;
        s32 distance;       /* 0C */
        s32 angle;          /* 10 */
        s32 pitch;          /* 14 */
        s32 unk18, unk1C, unk20;
        s32 oldDistance;    /* 24 */
        s32 oldAngle;       /* 28 */
        s32 oldPitch;       /* 2C */
        s32 unk30, unk34, unk38;
        s32 newDistance;    /* 3C */
        s32 newAngle;       /* 40 */
        s32 newPitch;       /* 44 */
        Vector_8003A264 target;  /* 48 */
        s32 unk58;
        s32 height;         /* 5C */
        s32 unk60, unk64;
        Vector_8003A264 oldTarget; /* 68 */
        s32 unk78, unk7C, unk80, unk84;
        Vector_8003A264 newTarget; /* 88 */
    } Camera_8003A264;
    typedef struct { u8 pad[0x14]; s16 x, y, z; u8 pad1A[0x3C]; s16 angle; u8 pad58[0x3F5]; u8 flag; } Player_8003A264;
    extern Player_8003A264 Player_work;
    extern Camera_8003A264 Camera_work;
    extern s32 Camera_follow_distance;
    extern Vector_8003A264 Camera_last_target;
    extern s32 Camera_last_distance;
    extern s32 Camera_last_angle;
    extern s32 Camera_last_pitch;

    Camera_work.lock = 2;
    Camera_work.blend = 0x40;
    Camera_work.oldTarget = Camera_last_target;
    Camera_follow_distance = 0x200;
    Camera_work.height = 0x96;
    Camera_work.newDistance = 0x200;
    Camera_work.newPitch = 0x30;
    Camera_work.modeStep = -4;
    Camera_work.oldDistance = Camera_last_distance;
    Camera_work.newTarget.x = Player_work.x;
    Camera_work.oldAngle = Camera_last_angle & 0xFFF;
    Player_work.flag = 0;
    Camera_work.oldPitch = Camera_last_pitch;
    Camera_work.newTarget.y = Player_work.y - 0x96;
    Camera_work.newTarget.z = Player_work.z;
    Camera_work.newAngle = (Player_work.angle + 0x800) & 0xFFF;
    if (Camera_work.newAngle < Camera_work.oldAngle) {
        s32 diff = Camera_work.oldAngle - Camera_work.newAngle;
        s32 wrapped = Camera_work.oldAngle - 0x1000;

        if (Camera_work.newAngle - wrapped < diff) {
            Camera_work.newAngle += 0x1000;
        }
    } else {
        s32 diff = Camera_work.newAngle - Camera_work.oldAngle;
        s32 wrapped = Camera_work.newAngle - 0x1000;

        if (Camera_work.oldAngle - wrapped < diff) {
            Camera_work.oldAngle += 0x1000;
        }
    }
}

/* After a map is loaded: gives every map block its starting life word from its model, then lights
   all the models. */
void Map_blocks_init(void) {
    typedef struct { u32 model; u32 pad[2]; } Entry_8003A3B4;
    typedef struct { u16 id; u16 pad[5]; } Id_8003A3B4;
    typedef struct { u32 model; u32 pad; } Model_8003A3B4;
    extern Entry_8003A3B4 Map_block_models[];
    extern Id_8003A3B4 Map_block_life[];
    extern Model_8003A3B4 Map_model_list[];
    void Light_bake_defaults();
    void Light_bake_map();
    s32 i;
    s32 j;

    for (i = 0; i < 0x800; i++) {
        if (Map_block_models[i].model != 0) {
            for (j = 0; j < 0x200; j++) {
                if (Map_model_list[j].model == 0) {
                    break;
                }
                if ((Map_model_list[j].model & 0xFFFFFF) == (Map_block_models[i].model & 0xFFFFFF)) {
                    Map_block_life[i].id = ((CELL_FACES *)((MODEL_DATA *)Map_block_models[i].model)->face_lists[0])->start_life;
                    break;
                }
            }
        }
    }
    Light_bake_defaults();
    Light_bake_map();
}

/* Sets the default baked lighting: light directions, light colours and back colour. */
void Light_bake_defaults(void) {
    extern s16 Light_bake_dir1_x;
    extern s16 Light_bake_dir1_y;
    extern s16 Light_bake_dir1_z;
    extern s16 Light_bake_dir2_x;
    extern s16 Light_bake_dir2_y;
    extern s16 Light_bake_dir2_z;
    extern s16 Light_bake_dir3_x;
    extern s16 Light_bake_dir3_y;
    extern s16 Light_bake_dir3_z;
    extern u8 Light_bake_color1_r;
    extern u8 Light_bake_color1_g;
    extern u8 Light_bake_color1_b;
    extern u8 Light_bake_color2_r;
    extern u8 Light_bake_color2_g;
    extern u8 Light_bake_color2_b;
    extern u8 Light_bake_color3_r;
    extern u8 Light_bake_color3_g;
    extern u8 Light_bake_color3_b;
    extern s32 Light_back_color_r;
    extern s32 Light_back_color_g;
    extern s32 Light_back_color_b;

    Light_bake_dir1_x = 2364;
    Light_bake_dir1_y = 2364;
    Light_bake_dir1_z = 2364;
    Light_bake_dir2_x = 2364;
    Light_bake_dir2_y = 2364;
    Light_bake_dir2_z = -2364;
    Light_bake_dir3_x = 0;
    Light_bake_dir3_y = 0;
    Light_bake_dir3_z = 0;
    Light_bake_color1_r = 0xA0;
    Light_bake_color1_g = 0xA0;
    Light_bake_color1_b = 0xA0;
    Light_bake_color2_r = 0x60;
    Light_bake_color2_g = 0x60;
    Light_bake_color2_b = 0x60;
    Light_bake_color3_r = 0x0;
    Light_bake_color3_g = 0x0;
    Light_bake_color3_b = 0x0;
    Light_back_color_r = 0xA0;
    Light_back_color_g = 0xA0;
    Light_back_color_b = 0xA0;
}

/* Bakes the current lighting into the face colours of every loaded model (parts 6 to 11 of each). */
void Light_bake_map(void) {
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_8003A538;
    typedef struct { u32 model; u32 pad; } Model_8003A538;
    extern u16 Light_bake_dir1_x;
    extern u16 Light_bake_dir1_y;
    extern u16 Light_bake_dir1_z;
    extern u16 Light_bake_dir2_x;
    extern u16 Light_bake_dir2_y;
    extern u16 Light_bake_dir2_z;
    extern u16 Light_bake_dir3_x;
    extern u16 Light_bake_dir3_y;
    extern u16 Light_bake_dir3_z;
    extern u8 Light_bake_color1_r;
    extern u8 Light_bake_color1_g;
    extern u8 Light_bake_color1_b;
    extern u8 Light_bake_color2_r;
    extern u8 Light_bake_color2_g;
    extern u8 Light_bake_color2_b;
    extern u8 Light_bake_color3_r;
    extern u8 Light_bake_color3_g;
    extern u8 Light_bake_color3_b;
    extern s32 Light_back_color_r;
    extern s32 Light_back_color_g;
    extern s32 Light_back_color_b;
    void SetBackColor();
    void SetLightMatrix();
    void SetColorMatrix();
    void Light_bake_faces();
    Matrix_8003A538 matrix;
    s32 i;
    u32 *list;
    u8 *face;
    u32 header;
    u32 count;
    u32 j;
    u32 part;

    SetBackColor(Light_back_color_r, Light_back_color_g, Light_back_color_b);
    matrix.m[0][0] = Light_bake_dir1_x;
    matrix.m[0][1] = Light_bake_dir1_y;
    matrix.m[0][2] = Light_bake_dir1_z;
    matrix.m[1][0] = Light_bake_dir2_x;
    matrix.m[1][1] = Light_bake_dir2_y;
    matrix.m[1][2] = Light_bake_dir2_z;
    matrix.m[2][0] = Light_bake_dir3_x;
    matrix.m[2][1] = Light_bake_dir3_y;
    matrix.m[2][2] = Light_bake_dir3_z;
    SetLightMatrix(&matrix);
    matrix.m[0][0] = Light_bake_color1_r << 4;
    matrix.m[1][0] = Light_bake_color1_g << 4;
    matrix.m[2][0] = Light_bake_color1_b << 4;
    matrix.m[0][1] = Light_bake_color2_r << 4;
    matrix.m[1][1] = Light_bake_color2_g << 4;
    matrix.m[2][1] = Light_bake_color2_b << 4;
    matrix.m[0][2] = Light_bake_color3_r << 4;
    matrix.m[1][2] = Light_bake_color3_g << 4;
    matrix.m[2][2] = Light_bake_color3_b << 4;
    SetColorMatrix(&matrix);
    for (i = 0; ((Model_8003A538 *)(MEM_STAGE_HED + 4))[i].model != 0; i++) {
        list = (u32 *)((((Model_8003A538 *)(MEM_STAGE_HED + 4))[i].model & 0xFFFFFF) + 0x18);
        for (part = 6; part < 12; part++, list++) {
            face = (u8 *)(*list & 0xFFFFFF);
            header = *(u32 *)face;
            face += (header & 0xFF) * 4 + 4;
            count = (header & 0x3F00) >> 7;
            for (j = 0; j < count; j += 2) {
                Light_bake_faces(face + j * 4);
            }
        }
    }
}

/* Bakes the current lighting into the model at the fixed address 0x801F6030 only. The game calls it
   after loading a support program's file; which model that is is unknown. */
void Light_bake_fixed_model(void) {
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_8003A744;
    typedef struct { u32 model; u32 pad; } Model_8003A744;
    extern u16 Light_bake_dir1_x;
    extern u16 Light_bake_dir1_y;
    extern u16 Light_bake_dir1_z;
    extern u16 Light_bake_dir2_x;
    extern u16 Light_bake_dir2_y;
    extern u16 Light_bake_dir2_z;
    extern u16 Light_bake_dir3_x;
    extern u16 Light_bake_dir3_y;
    extern u16 Light_bake_dir3_z;
    extern u8 Light_bake_color1_r;
    extern u8 Light_bake_color1_g;
    extern u8 Light_bake_color1_b;
    extern u8 Light_bake_color2_r;
    extern u8 Light_bake_color2_g;
    extern u8 Light_bake_color2_b;
    extern u8 Light_bake_color3_r;
    extern u8 Light_bake_color3_g;
    extern u8 Light_bake_color3_b;
    extern s32 Light_back_color_r;
    extern s32 Light_back_color_g;
    extern s32 Light_back_color_b;
    void SetBackColor();
    void SetLightMatrix();
    void SetColorMatrix();
    void Light_bake_faces();
    Matrix_8003A744 matrix;
    u8 *face;
    u32 *list;
    u32 mask;
    u32 header;
    u32 count;
    u32 j;
    u32 part;

    SetBackColor(Light_back_color_r, Light_back_color_g, Light_back_color_b);
    matrix.m[0][0] = Light_bake_dir1_x;
    matrix.m[0][1] = Light_bake_dir1_y;
    matrix.m[0][2] = Light_bake_dir1_z;
    matrix.m[1][0] = Light_bake_dir2_x;
    matrix.m[1][1] = Light_bake_dir2_y;
    matrix.m[1][2] = Light_bake_dir2_z;
    matrix.m[2][0] = Light_bake_dir3_x;
    matrix.m[2][1] = Light_bake_dir3_y;
    matrix.m[2][2] = Light_bake_dir3_z;
    SetLightMatrix(&matrix);
    matrix.m[0][0] = Light_bake_color1_r << 4;
    matrix.m[1][0] = Light_bake_color1_g << 4;
    matrix.m[2][0] = Light_bake_color1_b << 4;
    matrix.m[0][1] = Light_bake_color2_r << 4;
    matrix.m[1][1] = Light_bake_color2_g << 4;
    matrix.m[2][1] = Light_bake_color2_b << 4;
    matrix.m[0][2] = Light_bake_color3_r << 4;
    matrix.m[1][2] = Light_bake_color3_g << 4;
    matrix.m[2][2] = Light_bake_color3_b << 4;
    SetColorMatrix(&matrix);
    part = 6;
    mask = 0xFFFFFF;
    for (list = (u32 *)(MEM_MENU_STG + 0x48); part < 12; part++, list++) {
        face = (u8 *)(*list & mask);
        header = *(u32 *)face;
        face += (header & 0xFF) * 4 + 4;
        count = (header & 0x3F00) >> 7;
        for (j = 0; j < count; j += 2) {
            Light_bake_faces(face + j * 4);
        }
    }
}

#define ABS_8003A918(x) ((x) < 0 ? -(x) : (x))
#define LARGER_8003A918(a, b) (ABS_8003A918(a) > ABS_8003A918(b) ? (a) : (b))
/* Bakes light into a face list: rebuilds each face's normal from its packed corners and stores the
   lit colour in the face. */
void Light_bake_faces(LIGHT_FACE_GROUP *list) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_8003A918;
    typedef struct { s32 vx, vy, vz, pad; } Vec_8003A918;
    typedef struct { u8 r, g, b, cd; } Color_8003A918;
    void OuterProduct0();
    void VectorNormal();
    void NormalColorCol();
    SVec_8003A918 corner[3];
    Color_8003A918 white;
    Color_8003A918 lit;
    Vec_8003A918 edge1;
    Vec_8003A918 edge2;
    Vec_8003A918 cross;
    Vec_8003A918 scaled;
    u32 header;
    s32 count;
    s32 *face;
    s32 packed;
    s32 largest;
    s32 shift;

    header = list->faces_word;
    white.b = white.g = white.r = 0x80;
    count = header >> 24;
    face = (s32 *)(header & 0xFFFFFF);
    while (count-- != 0) {
        if ((face[0] << 5) >= 0 || (face[0] << 7) < 0) {
            packed = face[1];
            corner[0].vx = (s8)packed;
            corner[0].vy = -(u8)(packed >> 8);
            corner[0].vz = (s8)(packed >> 16);
            corner[1].vx = (s8)(packed >> 24);
            packed = face[2];
            corner[1].vy = -(u8)packed;
            corner[1].vz = (s8)(packed >> 8);
            corner[2].vx = (s8)(packed >> 16);
            corner[2].vy = -(u8)(packed >> 24);
            packed = face[3];
            corner[2].vz = (s8)packed;
            edge1.vx = corner[1].vx - corner[0].vx;
            edge1.vy = corner[1].vy - corner[0].vy;
            edge1.vz = corner[1].vz - corner[0].vz;
            edge2.vx = corner[2].vx - corner[0].vx;
            edge2.vy = corner[2].vy - corner[0].vy;
            edge2.vz = corner[2].vz - corner[0].vz;
            OuterProduct0(&edge1, &edge2, &cross);
            largest = LARGER_8003A918(cross.vx, cross.vy);
            if (largest < 0) {
                largest = -largest;
            }
            if (ABS_8003A918(cross.vz) < largest) {
                largest = LARGER_8003A918(cross.vx, cross.vy);
            } else {
                largest = cross.vz;
            }
            if (largest < 0) {
                largest = -largest;
            }
            for (shift = 0; largest >= 0x6883; largest >>= 1) {
                shift++;
            }
            scaled.vx = cross.vx >> shift;
            scaled.vy = cross.vy >> shift;
            scaled.vz = cross.vz >> shift;
            VectorNormal(&scaled, &edge1);
            corner[0].vx = edge1.vx;
            corner[0].vy = edge1.vy;
            corner[0].vz = edge1.vz;
            NormalColorCol(&corner[0], &white, &lit);
            face[0] = (*(u32 *)&lit & 0xFFFFFF) | (face[0] & 0xFF000000);
        }
        face += 4;
    }
}
#undef LARGER_8003A918
#undef ABS_8003A918

/* Returns the address of the loaded model with this id, or 0. */
u32 Model_find(u32 id) {
    typedef struct { u32 model; u32 pad; } Model_8003AC24;
    extern Model_8003AC24 Map_model_list[];
    u32 i;

    for (i = 0; Map_model_list[i].model != 0; i++) {
        if (i >= 0x800) {
            break;
        }
        if (((u32 *)MEM_STAGE_HED)[i * 2] == id) {
            return Map_model_list[i].model;
        }
    }
    return 0;
}

/* Gives a map block the model with this id and returns the model it had. */
u32 Map_block_model_set(s32 block, u32 id) {
    typedef struct { u32 model; u32 pad[2]; } Entry_8003AC9C;
    extern Entry_8003AC9C Map_block_models[];
    u32 Model_find();
    u32 old = Map_block_models[block].model;

    Map_block_models[block].model = Model_find(id);
    return old;
}

