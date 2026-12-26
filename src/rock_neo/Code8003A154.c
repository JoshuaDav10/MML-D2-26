#include "common.h"

/* Keep these routines in link order. */
/* Steps an angle toward the given one, limited to a range around the camera. */
s32 func_8003A154(s32 angle, s32 limit, s32 step) {
    extern s32 D_800A3968;
    s32 center = D_800A3968 & 0xFFF;
    s32 diff;
    s32 other;
    s32 wrapped;

    angle &= 0xFFF;
    if (angle < center) {
        diff = center - angle;
        {
            s32 low = center - 0x1000;

            other = angle - low;
        }
        if (other < diff) {
            if (step < other) {
                return angle - step;
            }
            if (angle + 0x1000 < center + limit) {
                return angle;
            }
            return center + limit;
        }
        if (step < diff) {
            return angle + step;
        }
        if (center - limit < angle) {
            return angle;
        }
        return center - limit;
    }
    diff = angle - center;
    wrapped = angle - 0x1000;
    other = center - wrapped;
    if (other < diff) {
        if (step < other) {
            return angle + step;
        }
        if (center - limit < wrapped) {
            return angle;
        }
        return center - limit;
    }
    if (step < diff) {
        return angle - step;
    }
    if (angle < center + limit) {
        return angle;
    }
    return center + limit;
}

/* Returns how far an angle is from the camera angle, the short way round. */
s32 func_8003A218(s32 angle) {
    extern s32 D_800A3968;
    s32 center = D_800A3968 & 0xFFF;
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

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8003A154", func_8003A264);
/* Links every live object entry to its model's id, then sets up the lighting. */
void func_8003A3B4(void) {
    typedef struct { u32 model; u32 pad[2]; } Entry_8003A3B4;
    typedef struct { u16 id; u16 pad[5]; } Id_8003A3B4;
    typedef struct { u32 model; u32 pad; } Model_8003A3B4;
    extern Entry_8003A3B4 D_8015C008[];
    extern Id_8003A3B4 D_8015C006[];
    extern Model_8003A3B4 D_8013A004[];
    void func_8003A480();
    void func_8003A538();
    s32 i;
    s32 j;

    for (i = 0; i < 0x800; i++) {
        if (D_8015C008[i].model != 0) {
            for (j = 0; j < 0x200; j++) {
                if (D_8013A004[j].model == 0) {
                    break;
                }
                if ((D_8013A004[j].model & 0xFFFFFF) == (D_8015C008[i].model & 0xFFFFFF)) {
                    D_8015C006[i].id = *(u16 *)(*(u8 **)(D_8015C008[i].model + 0x18) + 2);
                    break;
                }
            }
        }
    }
    func_8003A480();
    func_8003A538();
}

/* Sets the default light directions, light colours and back colour. */
void func_8003A480(void) {
    extern s16 D_80098870;
    extern s16 D_80098872;
    extern s16 D_80098874;
    extern s16 D_80098878;
    extern s16 D_8009887A;
    extern s16 D_8009887C;
    extern s16 D_80098880;
    extern s16 D_80098882;
    extern s16 D_80098884;
    extern u8 D_80098858;
    extern u8 D_80098859;
    extern u8 D_8009885A;
    extern u8 D_8009885C;
    extern u8 D_8009885D;
    extern u8 D_8009885E;
    extern u8 D_80098860;
    extern u8 D_80098861;
    extern u8 D_80098862;
    extern s32 D_80098900;
    extern s32 D_80098904;
    extern s32 D_80098908;

    D_80098870 = 2364;
    D_80098872 = 2364;
    D_80098874 = 2364;
    D_80098878 = 2364;
    D_8009887A = 2364;
    D_8009887C = -2364;
    D_80098880 = 0;
    D_80098882 = 0;
    D_80098884 = 0;
    D_80098858 = 0xA0;
    D_80098859 = 0xA0;
    D_8009885A = 0xA0;
    D_8009885C = 0x60;
    D_8009885D = 0x60;
    D_8009885E = 0x60;
    D_80098860 = 0x0;
    D_80098861 = 0x0;
    D_80098862 = 0x0;
    D_80098900 = 0xA0;
    D_80098904 = 0xA0;
    D_80098908 = 0xA0;
}

/* Loads the lighting matrices and relights every model's faces. */
void func_8003A538(void) {
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_8003A538;
    typedef struct { u32 model; u32 pad; } Model_8003A538;
    extern u16 D_80098870;
    extern u16 D_80098872;
    extern u16 D_80098874;
    extern u16 D_80098878;
    extern u16 D_8009887A;
    extern u16 D_8009887C;
    extern u16 D_80098880;
    extern u16 D_80098882;
    extern u16 D_80098884;
    extern u8 D_80098858;
    extern u8 D_80098859;
    extern u8 D_8009885A;
    extern u8 D_8009885C;
    extern u8 D_8009885D;
    extern u8 D_8009885E;
    extern u8 D_80098860;
    extern u8 D_80098861;
    extern u8 D_80098862;
    extern s32 D_80098900;
    extern s32 D_80098904;
    extern s32 D_80098908;
    void SetBackColor();
    void SetLightMatrix();
    void SetColorMatrix();
    void func_8003A918();
    Matrix_8003A538 matrix;
    s32 i;
    u32 *list;
    u8 *face;
    u32 header;
    u32 count;
    u32 j;
    u32 part;

    SetBackColor(D_80098900, D_80098904, D_80098908);
    matrix.m[0][0] = D_80098870;
    matrix.m[0][1] = D_80098872;
    matrix.m[0][2] = D_80098874;
    matrix.m[1][0] = D_80098878;
    matrix.m[1][1] = D_8009887A;
    matrix.m[1][2] = D_8009887C;
    matrix.m[2][0] = D_80098880;
    matrix.m[2][1] = D_80098882;
    matrix.m[2][2] = D_80098884;
    SetLightMatrix(&matrix);
    matrix.m[0][0] = D_80098858 << 4;
    matrix.m[1][0] = D_80098859 << 4;
    matrix.m[2][0] = D_8009885A << 4;
    matrix.m[0][1] = D_8009885C << 4;
    matrix.m[1][1] = D_8009885D << 4;
    matrix.m[2][1] = D_8009885E << 4;
    matrix.m[0][2] = D_80098860 << 4;
    matrix.m[1][2] = D_80098861 << 4;
    matrix.m[2][2] = D_80098862 << 4;
    SetColorMatrix(&matrix);
    for (i = 0; ((Model_8003A538 *)0x8013A004)[i].model != 0; i++) {
        list = (u32 *)((((Model_8003A538 *)0x8013A004)[i].model & 0xFFFFFF) + 0x18);
        for (part = 6; part < 12; part++, list++) {
            face = (u8 *)(*list & 0xFFFFFF);
            header = *(u32 *)face;
            face += (header & 0xFF) * 4 + 4;
            count = (header & 0x3F00) >> 7;
            for (j = 0; j < count; j += 2) {
                func_8003A918(face + j * 4);
            }
        }
    }
}

/* Loads the lighting matrices and relights the faces of one model's parts. */
void func_8003A744(void) {
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_8003A744;
    typedef struct { u32 model; u32 pad; } Model_8003A744;
    extern u16 D_80098870;
    extern u16 D_80098872;
    extern u16 D_80098874;
    extern u16 D_80098878;
    extern u16 D_8009887A;
    extern u16 D_8009887C;
    extern u16 D_80098880;
    extern u16 D_80098882;
    extern u16 D_80098884;
    extern u8 D_80098858;
    extern u8 D_80098859;
    extern u8 D_8009885A;
    extern u8 D_8009885C;
    extern u8 D_8009885D;
    extern u8 D_8009885E;
    extern u8 D_80098860;
    extern u8 D_80098861;
    extern u8 D_80098862;
    extern s32 D_80098900;
    extern s32 D_80098904;
    extern s32 D_80098908;
    void SetBackColor();
    void SetLightMatrix();
    void SetColorMatrix();
    void func_8003A918();
    Matrix_8003A744 matrix;
    u8 *face;
    u32 *list;
    u32 mask;
    u32 header;
    u32 count;
    u32 j;
    u32 part;

    SetBackColor(D_80098900, D_80098904, D_80098908);
    matrix.m[0][0] = D_80098870;
    matrix.m[0][1] = D_80098872;
    matrix.m[0][2] = D_80098874;
    matrix.m[1][0] = D_80098878;
    matrix.m[1][1] = D_8009887A;
    matrix.m[1][2] = D_8009887C;
    matrix.m[2][0] = D_80098880;
    matrix.m[2][1] = D_80098882;
    matrix.m[2][2] = D_80098884;
    SetLightMatrix(&matrix);
    matrix.m[0][0] = D_80098858 << 4;
    matrix.m[1][0] = D_80098859 << 4;
    matrix.m[2][0] = D_8009885A << 4;
    matrix.m[0][1] = D_8009885C << 4;
    matrix.m[1][1] = D_8009885D << 4;
    matrix.m[2][1] = D_8009885E << 4;
    matrix.m[0][2] = D_80098860 << 4;
    matrix.m[1][2] = D_80098861 << 4;
    matrix.m[2][2] = D_80098862 << 4;
    SetColorMatrix(&matrix);
    part = 6;
    mask = 0xFFFFFF;
    for (list = (u32 *)0x801F6048; part < 12; part++, list++) {
        face = (u8 *)(*list & mask);
        header = *(u32 *)face;
        face += (header & 0xFF) * 4 + 4;
        count = (header & 0x3F00) >> 7;
        for (j = 0; j < count; j += 2) {
            func_8003A918(face + j * 4);
        }
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8003A154", func_8003A918);
/* Looks up the model loaded under the given id, or 0. */
u32 func_8003AC24(u32 id) {
    typedef struct { u32 model; u32 pad; } Model_8003AC24;
    extern Model_8003AC24 D_8013A004[];
    u32 i;

    for (i = 0; D_8013A004[i].model != 0; i++) {
        if (i >= 0x800) {
            break;
        }
        if (((u32 *)0x8013A000)[i * 2] == id) {
            return D_8013A004[i].model;
        }
    }
    return 0;
}

/* Gives an object entry the model with the given id and returns the old one. */
u32 func_8003AC9C(s32 slot, u32 id) {
    typedef struct { u32 model; u32 pad[2]; } Entry_8003AC9C;
    extern Entry_8003AC9C D_8015C008[];
    u32 func_8003AC24();
    u32 old = D_8015C008[slot].model;

    D_8015C008[slot].model = func_8003AC24(id);
    return old;
}

