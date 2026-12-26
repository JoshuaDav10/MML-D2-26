#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002AB70", func_8002AB70);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002AB70", func_8002AEE4);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002AB70", func_8002B2C8);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002AB70", func_8002B644);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002AB70", func_8002BD48);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002AB70", func_8002C0C4);
/* Queues a translucent ground shadow for a model. */
void Model_Shadow_Trans(u8 *model, s32 type, s32 size, s32 blend)
{
    typedef struct { s16 rotX; s16 y; s16 z; s16 angle; s16 kind; s16 height; } Shadow_Model_Shadow_Trans;
    extern s32 D_800987D8;
    extern Shadow_Model_Shadow_Trans D_800ACE00[];
    extern s32 func_80048E6C();
    u32 n;
    s32 ground;

    n = D_800987D8;
    if (n < 0x40) {
        D_800ACE00[n].rotX = *(u16 *)(model + 0x14);
        if (*(s8 *)(model + 0x76) != 0) {
            ground = *(s16 *)(model + 0x16);
            D_800ACE00[n].y = ground;
        } else {
            ground = func_80048E6C(model);
            D_800ACE00[n].y = ground;
        }
        D_800ACE00[n].z = *(u16 *)(model + 0x18);
        D_800ACE00[n].angle = ((*(u16 *)(model + 0x56) - *(u16 *)(model + 0x116)) & 0xFFF) | ((size >> 6) << 12);
        D_800ACE00[n].kind = type | (blend << 14);
        D_800ACE00[n].height = ground - *(u16 *)(model + 0x16);
        D_800987D8++;
    }
}

/* Queues a ground shadow that is never drawn above the model. */
void func_8002C8CC(u8 *model, s32 type, s32 size, s32 blend)
{
    typedef struct { s16 rotX; s16 y; s16 z; s16 angle; s16 kind; s16 height; } Shadow_8002C8CC;
    extern s32 D_800987D8;
    extern Shadow_8002C8CC D_800ACE00[];
    extern s32 func_80048E6C();
    u32 n;
    s32 ground;
    s32 y;

    n = D_800987D8;
    if (n < 0x40) {
        D_800ACE00[n].rotX = *(u16 *)(model + 0x14);
        if (*(s8 *)(model + 0x76) != 0) {
            ground = *(s16 *)(model + 0x16);
            D_800ACE00[n].y = ground;
        } else {
            ground = func_80048E6C(model);
            if (ground < *(s16 *)(model + 0x16)) {
                ground = *(s16 *)(model + 0x16);
            }
            D_800ACE00[n].y = ground;
        }
        D_800ACE00[n].z = *(u16 *)(model + 0x18);
        D_800ACE00[n].angle = (*(u16 *)(model + 0x56) & 0xFFF) | ((size >> 6) << 12);
        D_800ACE00[n].kind = type | (blend << 14);
        D_800ACE00[n].height = ground - *(u16 *)(model + 0x16);
        D_800987D8++;
    }
}

/* Queues a ground shadow at a bare position. */
void func_8002CA10(u16 *pos, s32 type, s32 size, s32 angle)
{
    typedef struct { s16 rotX; s16 y; s16 z; s16 angle; s16 kind; s16 height; } Shadow_8002CA10;
    extern s32 D_800987D8;
    extern Shadow_8002CA10 D_800ACE00[];
    extern s32 func_80048EA4();
    u32 n;
    s16 ground;
    u16 z;

    n = D_800987D8;
    if (n < 0x40) {
        D_800ACE00[n].rotX = pos[0];
        ground = func_80048EA4(pos, 0, 0, 0xFFFF);
        D_800ACE00[n].y = ground;
        z = pos[2];
        D_800ACE00[n].angle = (angle & 0xFFF) | ((size >> 6) << 12);
        D_800ACE00[n].z = z;
        D_800ACE00[n].kind = type | (pos[3] << 14);
        D_800987D8++;
        D_800ACE00[n].height = ground - pos[1];
    }
}

/* Passes every queued entry to the drawing routine and empties the queue. */
void func_8002CB18(void) {
    typedef struct {
        s8 pad0[6];
        s16 attr;
        u16 pos;
        s16 height;
    } Entry_8002CB18;
    extern Entry_8002CB18 D_800ACE00[];
    extern s32 D_800987D8;
    void func_8002CBDC();
    s32 count = D_800987D8;
    s32 i;

    for (i = 0; i < count; i++) {
        s32 value = D_800ACE00[i].attr;
        s32 bank = value & 0xF000;
        s32 id = value & 0xFFF;

        value = D_800ACE00[i].pos;
        D_800ACE00[i].attr = (u32)value >> 14;
        func_8002CBDC(&D_800ACE00[i], value & 0x3FFF, bank >> 6, id, D_800ACE00[i].height);
    }
    D_800987D8 = 0;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002AB70", func_8002CBDC);
M2C_UNK func_800177CC(M2C_UNK, M2C_UNK);
extern s32 D_800987D8;
extern s32 D_800988FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8002CFA4(void) {
    func_800177CC(0x8015BC00, 0x8015BFFC);
    D_800987D8 = 0;
    *(s8 *)0x1F800075 = 0;
    *(s16 *)0x1F800004 = 0;
    *(s16 *)0x1F800006 = 0xE00;
    D_800988FC = 0;
    *(s16 *)0x1F800076 = 0xE00;
}

/* Builds the two packed cell codes for a pair of grid indices and draws each. */
void func_8002D004(s32 unused, u32 first, u32 second) {
    void func_8002D0D0();
    u32 row;
    u32 column;
    row = first / 6;
    column = first % 6;
    row *= 0x33;
    column *= 0x2A;
    func_8002D0D0(0x800F7820, (row << 8) | column);
    row = second / 6;
    column = second % 6;
    row *= 0x33;
    column *= 0x2A;
    func_8002D0D0(0x800F7830, (row << 8) | column);
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002AB70", func_8002D0D0);
/* Returns the address of the 12-byte record named by a packed group/part/slot/index code. */
s32 func_8002D22C(s32 model, u32 code) {
    typedef struct {
        u8 pad0[8];
        s32 lists[3];
    } Part_8002D22C;
    Part_8002D22C *parts = (Part_8002D22C *)*(s32 *)(model + (code >> 24) * 4 + 0x70);
    u32 n = (code >> 8) & 0xFF;
    u32 slot = (code >> 16) & 0xFF;

    return parts[1 + n].lists[slot - 1] + (code & 0xFF) * 0xC;
}

/* Copies eight bytes into the 12-byte record named by a packed group/part/slot/index code. */
void func_8002D27C(s32 model, u32 code, void *source) {
    typedef struct {
        u8 pad0[8];
        s32 lists[3];
    } Part_8002D27C;
    typedef struct {
        s32 x;
        s32 y;
    } Pair_8002D27C;
    Part_8002D27C *parts = (Part_8002D27C *)*(s32 *)(model + (code >> 24) * 4 + 0x70);
    u32 n = (code >> 8) & 0xFF;
    u32 slot = (code >> 16) & 0xFF;
    Pair_8002D27C *dest = (Pair_8002D27C *)(parts[1 + n].lists[slot - 1] + (code & 0xFF) * 0xC);

    dest->x = ((Pair_8002D27C *)source)->x;
    dest->y = ((Pair_8002D27C *)source)->y;
}

/* Returns the address of the 8-byte record named by a packed group/part/index code. */
s32 func_8002D2DC(s32 arg0, u32 code) {
    typedef struct {
        u8 pad0[0x70];
        u8 *groups[1];
    } Model_8002D2DC;
    u8 *parts = ((Model_8002D2DC *)arg0)->groups[code >> 24];
    u32 n = (code >> 8) & 0xFF;

    return *(s32 *)(parts + n * 0x14 + 0x24) + (code & 0xFF) * 8;
}

