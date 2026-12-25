#include "common.h"
#include "stage_actor_update.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_80101E68(s8);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010AFC0[])(u8 *);
extern void (*D_8010C73C[])(u8 *);
extern void (*D_8010C76C[])(u8 *);
extern void (*D_8010C7BC[])(u8 *);
extern void (*D_8010C858[])(u8 *);
extern void (*D_8010C8B4[])(u8 *);
extern void (*D_8010C920[])(u8 *);
extern void (*D_8010C930[])(u8 *);
extern void (*D_8010C93C[])(u8 *);
extern void (*D_8010C954[])(u8 *);
extern void (*D_8010C968[])(u8 *);
extern void (*D_8010C974[])(u8 *);
extern void (*D_8010C9AC[])(u8 *);
extern void (*D_8010CBB8[])(u8 *);
extern void (*D_80111C84[])(u8 *);
extern void (*D_80111C9C[])(u8 *);
extern void (*D_80111D14[])(u8 *);
extern void (*D_80111D20[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100200);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100268);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010044C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801004F4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100594);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100890);

void func_80100948(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(24);
        evp->x4 = 0xFF;
    }
}

void func_8010098C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(11);
        evp->x4 = 0xFF;
    }
}

void func_801009D0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(12);
        evp->x4 = 0xFF;
    }
}

void func_80100A14(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(47);
        evp->x4 = 0xFF;
    }
}

void func_80100A58(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(8);
        evp->x4 = 0xFF;
    }
}

void func_80100A9C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(13);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100AE0);

void func_80100AFC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(32);
        evp->x4 = 0xFF;
    }
}

void func_80100B40(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(12);
        evp->x4 = 0xFF;
    }
}

void func_80100B84(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(9);
        evp->x4 = 0xFF;
    }
}

void func_80100BC8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(14);
        evp->x4 = 0xFF;
    }
}

void func_80100C0C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(25);
        evp->x4 = 0xFF;
    }
}

void func_80100C50(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(16);
        evp->x4 = 0xFF;
    }
}

void func_80100C94(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(19);
        evp->x4 = 0xFF;
    }
}

void func_80100CD8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(48);
        evp->x4 = 0xFF;
    }
}

void func_80100D1C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(9);
        evp->x4++;
    }
}

void func_80100D68(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(14);
        evp->x4 = 0xFF;
    }
}

void func_80100DAC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(25);
        evp->x4 = 0xFF;
    }
}

void func_80100DF0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(16);
        evp->x4 = 0xFF;
    }
}

void func_80100E34(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(19);
        evp->x4 = 0xFF;
    }
}

void func_80100E78(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(48);
        evp->x4 = 0xFF;
    }
}

void func_80100EBC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(10);
        evp->x4 = 0xFF;
    }
}

void func_80100F00(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(15);
        func_80101E68(55);
        evp->x4 = 0xFF;
    }
}

void func_80100F4C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(26);
        evp->x4 = 0xFF;
    }
}

void func_80100F90(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(17);
        evp->x4 = 0xFF;
    }
}

void func_80100FD4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(20);
        evp->x4 = 0xFF;
    }
}

void func_80101018(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(49);
        evp->x4 = 0xFF;
    }
}

void func_8010105C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(10);
        evp->x4 = 0xFF;
    }
}

void func_801010A0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(15);
        func_80101E68(55);
        evp->x4 = 0xFF;
    }
}

void func_801010EC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(26);
        evp->x4 = 0xFF;
    }
}

void func_80101130(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(17);
        evp->x4 = 0xFF;
    }
}

void func_80101174(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(20);
        evp->x4 = 0xFF;
    }
}

void func_801011B8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(49);
        evp->x4 = 0xFF;
    }
}

void func_801011FC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(21);
        evp->x4 = 0xFF;
    }
}

void func_80101240(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(23);
        evp->x4 = 0xFF;
    }
}

void func_80101284(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(27);
        evp->x4 = 0xFF;
    }
}

void func_801012C8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(18);
        evp->x4 = 0xFF;
    }
}

void func_8010130C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(22);
        evp->x4 = 0xFF;
    }
}

void func_80101350(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(50);
        evp->x4 = 0xFF;
    }
}

void func_80101394(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(21);
        evp->x4 = 0xFF;
    }
}

void func_801013D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(23);
        evp->x4 = 0xFF;
    }
}

void func_8010141C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(27);
        evp->x4 = 0xFF;
    }
}

void func_80101460(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(18);
        evp->x4 = 0xFF;
    }
}

void func_801014A4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(22);
        evp->x4 = 0xFF;
    }
}

void func_801014E8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(50);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010152C);

void func_80101588(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(35);
        evp->x4 = 0xFF;
    }
}

void func_801015CC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(38);
        evp->x4 = 0xFF;
    }
}

void func_80101610(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(41);
        evp->x4 = 0xFF;
    }
}

void func_80101654(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(44);
        evp->x4 = 0xFF;
    }
}

void func_80101698(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(51);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801016DC);

void func_80101738(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(36);
        evp->x4 = 0xFF;
    }
}

void func_8010177C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(39);
        evp->x4 = 0xFF;
    }
}

void func_801017C0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(42);
        evp->x4 = 0xFF;
    }
}

void func_80101804(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(45);
        evp->x4 = 0xFF;
    }
}

void func_80101848(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(52);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010188C);

void func_801018E8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(37);
        evp->x4 = 0xFF;
    }
}

void func_8010192C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(40);
        evp->x4 = 0xFF;
    }
}

void func_80101970(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(43);
        evp->x4 = 0xFF;
    }
}

void func_801019B4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(46);
        evp->x4 = 0xFF;
    }
}

void func_801019F8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(53);
        evp->x4 = 0xFF;
    }
}

void func_80101A3C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(56);
        evp->x4 = 0xFF;
    }
}

void func_80101A80(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(57);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101AC4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101B24);

void func_80101B44(u8 *work) {
    D_8010AFC0[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101B80);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101C1C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101E40);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101E68);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101F58);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010207C);

void func_8010215C(u8 *work) {
    D_8010C73C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102198);

extern ActorParams D_8010C1E0[];
s32 func_80104AC4(struct ACTOR_WORK *, s16, s32);
void func_8010491C(UpdateActor *);
extern void (*D_8010C748[])(UpdateActor *);

void func_80102358(UpdateActor *actor) {
    ActorParams *params = &D_8010C1E0[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80104AC4((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010491C(actor);
    }
    D_8010C748[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102514);

void func_80102534(u8 *work) {
    D_8010C76C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102570);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801025E0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102654);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801026BC);

void func_801026D8(u8 *work) {
    D_8010C7BC[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102714);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010276C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801028D0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801029B4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801029DC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102A58);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102AD4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102B38);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102C20);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102CDC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102D80);

void func_80102DC4(u8 *work) {
    D_8010C858[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102E00);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102E34);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102FA0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103174);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801032A4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801032CC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103374);

void func_80103400(u8 *work) {
    D_8010C8B4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010343C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103498);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801036C0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103860);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103888);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103930);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103994);

void func_801039E4(u8 *work) {
    D_8010C920[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103A20);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103B0C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103BE0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103C84);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103D08);

void func_80103DCC(u8 *work) {
    D_8010C930[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103E08);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103EF4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103FC8);

void func_8010408C(u8 *work) {
    D_8010C93C[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801040C8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010421C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010426C);

void func_801042D0(u8 *work) {
    D_8010C954[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010430C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010446C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801044F4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801045AC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104604);

void func_801046D8(u8 *work) {
    D_8010C968[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104714);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801047FC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010487C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010491C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104984);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104A24);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104A34);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104A74);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104AC4);

void func_80104B6C(u8 *work) {
    D_8010C974[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104BA8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104CB8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104E08);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104E28);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104F7C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010506C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801051EC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010528C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801053BC);

void func_80105474(u8 *work) {
    D_8010C9AC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801054B0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801055F0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80105794);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801057B4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801058CC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80105A8C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80105B18);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80105C08);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106048);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801060E8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801061D8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106568);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801065FC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801067A8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106918);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106A24);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106B28);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106BCC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106BEC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106C5C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106E84);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106F90);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107264);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010754C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801076F0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801077E8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107850);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801078A0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107990);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107C24);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107CB8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107DB0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107EB0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107F60);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107F80);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107FF4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801083E4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010849C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801085EC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108794);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801088BC);

void func_801089B8(u8 *work) {
    D_8010CBB8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801089F4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108CAC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108D18);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108E40);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108EAC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108FD0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108FD8);

void func_80108FE0(u8 *work) {
    D_80111C84[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010901C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801090CC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010919C);

void func_80109218(u8 *work) {
    D_80111C9C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109254);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801092F8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801094D8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010967C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109754);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801097E0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801099D8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109A60);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109B28);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109BE8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109C8C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109CCC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109EB8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109F34);

void func_80109FA0(u8 *work) {
    D_80111D14[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109FDC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109FE8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A044);

void func_8010A248(u8 *work) {
    D_80111D20[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A284);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A2D4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A32C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A484);
