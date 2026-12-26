#include "common.h"
#include "auto_draft.h"

/* The per-entity "act" trampoline: unless the routine byte is the 0xFF dead
 * sentinel, call slot 1 of the vtable at 0xA4. This body appears 34 times
 * across the level files.
 *
 * Caveat: the target sets up no $a0 (the parameter is already in place), so
 * `act(work)` and `act()` are byte-identical -- the byte match does NOT prove
 * the callee takes an argument. The (work) form is kept as the sensible one.
 *
 * Mirror lives at src/ST03B/... Keep in sync.
 */
typedef struct ENTITY_FUNCS {
    void (*init)(void *);
    void (*act)(void *);
} ENTITY_FUNCS;

typedef struct ENTITY_WORK {
    u8             pad0[0x8];
    u8             routine;      /* 0x008; 0xFF = dead */
    u8             pad9[0xA4 - 0x9];
    ENTITY_FUNCS  *funcs;        /* 0x0A4 */
} ENTITY_WORK;

void func_80104B40(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104B40", func_80104B80);

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_80104CFC(void) {
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104B40", func_80104D04);

M2C_UNK func_80030150(void *, void *);
extern s32 (*D_80116860[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104EBC(void *arg0) {
    D_80116860[M2C_FIELD(arg0, s8 *, 0xC)]();
    func_80030150(arg0 + 0x428, arg0 + 0x438);
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
void *func_8001EAE8(u8 *);
extern s8 D_800B51B8;
extern s8 D_800B51B9;
extern s32 D_800B51BC;
extern u8 *D_800BC7F0;
extern u8 D_80116794[];
extern u8 D_801167E8[];
extern u8 D_80116810[];

// Sets up the scene's display data and spawns its two objects.
void func_80104F1C(u8 *actor) {
    u8 *obj;

    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = D_80116794;
    *(u8 **)(actor + 0xA4) = D_80116810;
    obj = func_8001EAE8(D_801167E8);
    obj[6] &= 0xDF;
    func_8001EAE8(D_801167E8 + 0x14);
    D_800B51B8 = 3;
    D_800B51B9 = 0;
    D_800B51BC = 0;
}

void func_80104FB4(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_WORDS(D_80100174, "0x00000000");
