#include "common.h"

/* Keep these routines in link order. */
/* Apply the hit an actor has received to the target it names, then clear the hit. */
s32 func_80037694(u8 *actor, s32 amount) {
    s32 func_80049C24();
    void func_8003777C(u16, s32);
    void func_8004B414();
    s32 hit;

    if (*(u32 *)(actor + 0xC4) & 0xFF000000) {
        return 0x7FFF;
    }
    hit = func_80049C24(actor);
    if (hit != 0) {
        if (hit > 0 && (hit & 0xFFFF) <= 0x7FFF && (hit & 0xF0000)) {
            func_8003777C(hit, amount);
        }
        func_8004B414(actor);
        return hit;
    }
    return 0;
}

/* Damage the breakable object that a hit code refers to, if it names one. */
void func_80037738(s32 hit, s32 amount) {
    void func_8003777C(u16, s32);

    if (hit > 0 && (hit & 0xFFFF) <= 0x7FFF && (hit & 0xF0000)) {
        func_8003777C(hit, amount);
    }
}

/* Take damage off a breakable object's life and destroy it when none is left. */
void func_8003777C(u16 id, u32 damage) {
    typedef struct { u16 life; u16 pad[5]; } Life_8003777C;
    typedef struct { s32 *info; s32 pad[2]; } Ref_8003777C;
    extern Ref_8003777C D_8015C008[];
    void func_80037818();
    void func_80037C50();
    Life_8003777C *rec;
    u32 life;
    s32 left;

    rec = &((Life_8003777C *)0x8015C006)[id];
    life = rec->life;
    left = (life & 0xFFF) - (damage >> (life >> 12));
    if (left <= 0) {
        if (*D_8015C008[id].info < 0) {
            func_80037818(id);
        } else {
            func_80037C50(id);
        }
    } else {
        rec->life = (life & 0xF000) | left;
    }
}

/* Zero a breakable object's life and burst it into debris. */
void func_80037818(u16 id) {
    typedef struct { u16 life; u16 pad[5]; } Life_80037818;
    void func_80037890();
    Life_80037818 *rec;
    u32 life;

    rec = &((Life_80037818 *)0x8015C006)[id];
    life = rec->life;
    rec->life = 0;
    if ((life >> 12) == 0) {
        func_80037890(0, 4, id);
    } else {
        func_80037890(4, 4, id);
    }
}

