#include "common.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80115370[])(u8 *);
extern void (*D_801166A8[])(u8 *);
extern void (*D_801166B4[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80101918);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80101B2C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80101B70);

void func_80101D18(u8 *work) {
    D_80115370[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80101D54);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80102224);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_8010263C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80102DBC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80103578);
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103A88(void) {
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80103AB0);
extern u32 D_8011536C;
extern u8 *D_8011CB30[];
s32 func_8002FE74(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Runs the handler of every object queued in the bit mask. */
void func_80103BA0(void) {
    s32 i;
    u8 *obj;
    s32 kind;

    for (i = 0; D_8011536C != 0; i++) {
        if (D_8011536C & (0x80000000 >> i)) {
            obj = D_8011CB30[i];
            kind = func_8002FE74(obj[1]);
            switch (kind) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            D_8011536C &= ~(0x80000000 >> i);
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80103CC4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80103DC4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80103EBC);
M2C_UNK func_80039820();
M2C_UNK func_80042314(M2C_UNK *);
extern s8 D_800A395C;
extern u8 D_800B526D;
extern s32 D_800B55D8;
extern s32 D_800B55DC;
extern s32 D_800B55E0;
extern s16 D_800B55E8;
extern s16 D_800B55EA;
extern s16 D_800B55EC;
extern s16 D_800B55F0;
extern s16 D_800B55F2;
extern s16 D_800B55F4;
extern s16 D_800C0F96;
extern s16 D_800C0F9A;
extern u8 D_8011CA88;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801041C8(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (D_8011CA88 != 0) {
            D_800B55E8 = 0x1884;
            D_800B55EA = -1;
            D_800B55EC = 0x407E;
            D_800B55D8 = 0x18840000;
            D_800B55DC = 0xFFFF0000;
            D_800B55E0 = 0x407E0000;
            D_800B55F0 = 0;
            D_800B55F2 = 0x800;
            D_800B55F4 = 0;
            D_800B526D |= 0x10;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s16 *, 0x18) = 0x413C;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x24) = 0x413C0000;
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xC) = 0x69;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 4) = 0;
        D_800C0F9A = 0;
        D_800C0F96 = 0;
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
        return;
    case 1:
        func_80042314(&Player_work);
        D_800A395C = 1;
        func_80039820();
        M2C_FIELD(arg0, s8 *, 0) = 0;
        return;
    }
}

void func_80104328(u8 *work) {
    D_801166A8[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80104364);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_801044A4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80104778);

void func_8010489C(u8 *work) {
    D_801166B4[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_801048D8);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_801048E0);
M2C_UNK func_80030150(void *, void *);
extern s32 (*D_80116790[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104A74(void *arg0) {
    D_80116790[M2C_FIELD(arg0, s8 *, 0xC)]();
    func_80030150(arg0 + 0x428, arg0 + 0x438);
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 D_800B51B8;
extern s8 D_800B51B9;
extern s32 D_800B51BC;
extern M2C_UNK *D_800BC7F0;
extern M2C_UNK D_801166C0;
extern M2C_UNK D_80116768;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104AD4(void *arg0) {
    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = &D_801166C0;
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80116768;
    D_800B51B8 = 3;
    D_800B51B9 = 0;
    D_800B51BC = 0;
}

