#ifndef STAGE_PLAYER_MOVE_H
#define STAGE_PLAYER_MOVE_H

#include "types.h"
/* The player's work area as the move routines in player.c see it. */
typedef struct {
    s16 x, y, z, w;
} PlayerMovePos;
typedef struct {
    u16 both, right;       /* sideways mask, and the half that means right */
    u16 bothZ, back;       /* the same for forward and back */
} PlayerMovePad;
typedef struct {
    u8 pad00[0x8];
    u8 mode;               /* 0x08 */
    u8 action;             /* 0x09 */
    u8 step;               /* 0x0A */
    u8 side;               /* 0x0B */
    u8 pad0C[0x14 - 0xC];
    PlayerMovePos pos;     /* 0x14 */
    s32 fixedX;            /* 0x1C */
    s32 fixedY;            /* 0x20 */
    s32 fixedZ;            /* 0x24 */
    u8 pad28[0x2C - 0x28];
    PlayerMovePos lastPos; /* 0x2C */
    u8 pad34[0x44 - 0x34];
    s16 speedX;            /* 0x44 */
    s16 speedY;            /* 0x46 */
    s16 speedZ;            /* 0x48 */
    u8 pad4A[0x56 - 0x4A];
    s16 yaw;               /* 0x56 */
    u8 pad58[0x6E - 0x58];
    s16 life;              /* 0x6E */
    u8 pad70;
    u8 x71;                /* 0x71 */
    u8 pad72[0x74 - 0x72];
    s8 airborne;           /* 0x74 */
    s8 x75;                /* 0x75 */
    s8 x76;                /* 0x76 */
    u8 pad77;
    s16 *box;              /* 0x78 */
    u8 pad7C[0xA4 - 0x7C];
    u8 animFrame;          /* 0xA4 */
    u8 padA5;
    s8 animCue;            /* 0xA6 */
    s8 animEnd;            /* 0xA7: -1 when the animation is over */
    u8 padA8[0xAC - 0xA8];
    u8 anim;               /* 0xAC */
    u8 lastAnim;           /* 0xAD */
    u8 padAE[0xB4 - 0xAE];
    s16 turn;              /* 0xB4 */
    u8 padB6[0x100 - 0xB6];
    u8 armFrame;           /* 0x100 */
    u8 pad101[0x104 - 0x101];
    u8 armAnim;            /* 0x104 */
    u8 x105;               /* 0x105 */
    u8 pad106[0x108 - 0x106];
    u16 x108;              /* 0x108 */
    u8 pad10A[0x110 - 0x10A];
    s8 x110;               /* 0x110 */
    u8 x111;               /* 0x111 */
    s8 heading;            /* 0x112: 0 to 3, which way the body faces */
    u8 pad113[0x116 - 0x113];
    s16 headingYaw;        /* 0x116 */
    u8 pad118[0x11C - 0x118];
    u16 held;              /* 0x11C */
    u16 pressed;           /* 0x11E */
    u8 pad120[0x124 - 0x120];
    u16 keyForward;        /* 0x124 */
    u16 keyBack;           /* 0x126 */
    u16 keyTurnA;          /* 0x128 */
    u16 keyTurnB;          /* 0x12A */
    u16 keySideA;          /* 0x12C */
    u16 keySideB;          /* 0x12E */
    u8 pad130[0x134 - 0x130];
    u16 keyDash;           /* 0x134 */
    u8 pad136[0x138 - 0x136];
    u16 keyJump;           /* 0x138 */
    u8 pad13A[0x144 - 0x13A];
    PlayerMovePad steer[4]; /* 0x144 */
    u8 pad164[0x168 - 0x164];
    u8 x168;               /* 0x168 */
    u8 x169;               /* 0x169 */
    s8 x16A;               /* 0x16A */
    u8 options;            /* 0x16B */
    u8 pad16C[0x174 - 0x16C];
    s8 armFlags;           /* 0x174 */
    u8 pad175[0x178 - 0x175];
    u16 x178;              /* 0x178 */
    u8 pad17A[0x44A - 0x17A];
    u8 dashCount;          /* 0x44A */
    u8 pad44B[0x44D - 0x44B];
    u8 x44D;               /* 0x44D */
} PlayerMove;

#endif
