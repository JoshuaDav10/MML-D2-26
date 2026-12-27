#include "common.h"

/* Keep these routines in link order. */
/* Slab shapes 0x20 to 0x2F: tests the position at 0x1F8000C0 against half a box, cut along its diagonal with the
   high x, low z half taken away. First shifts the box by the body's reach, toward the missing half (shape 0x25: away
   from it). When inside, leaves the box of the solid part at that row and column in scratchpad. Returns 0 outside;
   1 when the position before the move was already on the solid side of the slant; 2 when not. */
s32 func_8004E490(s16 *box, s32 shape) {
    typedef struct { s16 x, y, z, pad; } Pos_8004E490;
    typedef struct { u16 x1, x0, z1, z0, bottom, top; } Margin_8004E490;
#define PROBE_8004E490 ((Pos_8004E490 *)0x1F8000C0)
#define BEFORE_8004E490 ((Pos_8004E490 *)0x1F8000C8)
#define MARGIN_8004E490 ((Margin_8004E490 *)0x1F800124)
    s32 x0, x1, z0, z1;
    s32 width, depth;
    s32 px, pz;
    s32 oldX, oldZ;
    s32 result;
    s32 edgeX, edgeZ;

    if (shape != 0x25) {
        x0 = box[0] += MARGIN_8004E490->x0;
        x1 = box[1] -= MARGIN_8004E490->x1;
        z0 = box[2] -= MARGIN_8004E490->z0;
        z1 = box[3] += MARGIN_8004E490->z1;
    } else {
        x0 = box[0] -= MARGIN_8004E490->x0;
        x1 = box[1] += MARGIN_8004E490->x1;
        z0 = box[2] += MARGIN_8004E490->z0;
        z1 = box[3] -= MARGIN_8004E490->z1;
    }
    width = x1 - x0;
    depth = z1 - z0;
    pz = PROBE_8004E490->z;
    edgeX = x0 + (pz - z0) * width / depth + 4;
    if (x1 < edgeX) {
        edgeX = x1;
    }
    px = PROBE_8004E490->x;
    edgeZ = z0 + (px - x0) * depth / width - 4;
    if (edgeZ < z0) {
        edgeZ = z0;
    }
    if (x0 < px && px < edgeX && edgeZ < pz && pz < z1) {
        *(s16 *)0x1F8000F0 = x0;
        *(s16 *)0x1F8000F8 = edgeX;
        *(s16 *)0x1F8000F4 = edgeZ;
        *(s16 *)0x1F8000FC = z1;
        oldZ = BEFORE_8004E490->z;
        edgeX = x0 + (oldZ - z0) * width / depth;
        oldX = BEFORE_8004E490->x;
        edgeZ = z0 + (oldX - x0) * depth / width;
        if (oldX < edgeX || edgeZ < oldZ) {
            result = 1;
        } else {
            result = 2;
        }
    } else {
        result = 0;
    }
    return result;
#undef PROBE_8004E490
#undef BEFORE_8004E490
#undef MARGIN_8004E490
}

/* Slab shapes 0x30 to 0x3F: tests the position at 0x1F8000C0 against half a box, cut along its diagonal with the
   low x, low z half taken away. First shifts the box by the body's reach, toward the missing half (shape 0x35: away
   from it). When inside, leaves the box of the solid part at that row and column in scratchpad. Returns 0 outside;
   1 when the position before the move was already on the solid side of the slant; 2 when not. */
s32 func_8004E750(s16 *box, s32 shape) {
    typedef struct { s16 x, y, z, pad; } Pos_8004E750;
    typedef struct { u16 x1, x0, z1, z0, bottom, top; } Margin_8004E750;
#define PROBE_8004E750 ((Pos_8004E750 *)0x1F8000C0)
#define BEFORE_8004E750 ((Pos_8004E750 *)0x1F8000C8)
#define MARGIN_8004E750 ((Margin_8004E750 *)0x1F800124)
    s32 x0, x1, z0, z1;
    s32 width, depth;
    s32 px, pz;
    s32 oldX, oldZ;
    s32 result;
    s32 edgeX, edgeZ;

    if (shape != 0x35) {
        x0 = box[0] -= MARGIN_8004E750->x0;
        x1 = box[1] += MARGIN_8004E750->x1;
        z0 = box[2] -= MARGIN_8004E750->z0;
        z1 = box[3] += MARGIN_8004E750->z1;
    } else {
        x0 = box[0] += MARGIN_8004E750->x0;
        x1 = box[1] -= MARGIN_8004E750->x1;
        z0 = box[2] += MARGIN_8004E750->z0;
        z1 = box[3] -= MARGIN_8004E750->z1;
    }
    width = x1 - x0;
    depth = z1 - z0;
    pz = PROBE_8004E750->z;
    edgeX = x1 - (pz - z0) * width / depth - 4;
    if (edgeX < x0) {
        edgeX = x0;
    }
    px = PROBE_8004E750->x;
    edgeZ = z1 - (px - x0) * depth / width - 4;
    if (edgeZ < z0) {
        edgeZ = z0;
    }
    if (edgeX < px && px < x1 && edgeZ < pz && pz < z1) {
        *(s16 *)0x1F8000F0 = edgeX;
        *(s16 *)0x1F8000F8 = x1;
        *(s16 *)0x1F8000F4 = edgeZ;
        *(s16 *)0x1F8000FC = z1;
        oldZ = BEFORE_8004E750->z;
        edgeX = x1 - (oldZ - z0) * width / depth;
        oldX = BEFORE_8004E750->x;
        edgeZ = z1 - (oldX - x0) * depth / width;
        if (edgeX < oldX || edgeZ < oldZ) {
            result = 1;
        } else {
            result = 2;
        }
    } else {
        result = 0;
    }
    return result;
#undef PROBE_8004E750
#undef BEFORE_8004E750
#undef MARGIN_8004E750
}

/* How far a moving body reaches on each side of its centre. */
typedef struct {
    s16 left;
    s16 right;
    s16 near;
    s16 far;
} Reach_8004EA10;

/* Slab shapes 0x40 to 0x4F: tests the position at 0x1F8000C0 against half a box, cut along its diagonal with the
   high x, high z half taken away. First shifts the box by the body's reach, toward the missing half (shape 0x45: away
   from it). When inside, leaves the box of the solid part at that row and column in scratchpad. Returns 0 outside;
   1 when the position before the move was already on the solid side of the slant; 2 when not. */
s32 func_8004EA10(s16 *box, s32 kind) {
    s16 *position;
    s32 left;
    s32 right;
    s32 near;
    s32 far;
    s32 width;
    s32 depth;
    s32 edgeX;
    s32 edgeZ;
    s32 x;
    s32 z;
    s32 prevX;
    s32 prevZ;
    s32 result;

    if (kind != 0x45) {
        left = box[0] += ((Reach_8004EA10 *)0x1F800124)->right;
        right = box[1] -= ((Reach_8004EA10 *)0x1F800124)->left;
        near = box[2] += ((Reach_8004EA10 *)0x1F800124)->far;
        far = box[3] -= ((Reach_8004EA10 *)0x1F800124)->near;
    } else {
        left = box[0] -= ((Reach_8004EA10 *)0x1F800124)->right;
        right = box[1] += ((Reach_8004EA10 *)0x1F800124)->left;
        near = box[2] -= ((Reach_8004EA10 *)0x1F800124)->far;
        far = box[3] += ((Reach_8004EA10 *)0x1F800124)->near;
    }
    width = right - left;
    depth = far - near;
    position = (s16 *)0x1F8000C0;
    z = position[2];
    edgeX = right - (z - near) * width / depth + 4;
    if (right < edgeX) {
        edgeX = right;
    }
    x = position[0];
    edgeZ = far - (x - left) * depth / width + 4;
    if (far < edgeZ) {
        edgeZ = far;
    }
    if (left < x && x < edgeX && near < z && z < edgeZ) {
        *(s16 *)0x1F8000F0 = left;
        *(s16 *)0x1F8000F8 = edgeX;
        *(s16 *)0x1F8000F4 = near;
        *(s16 *)0x1F8000FC = edgeZ;
        prevZ = *(s16 *)0x1F8000CC;
        edgeX = right - (prevZ - near) * width / depth;
        prevX = *(s16 *)0x1F8000C8;
        edgeZ = far - (prevX - left) * depth / width;
        if (prevX < edgeX || prevZ < edgeZ) {
            result = 1;
        } else {
            result = 2;
        }
    } else {
        result = 0;
    }
    return result;
}

/* How far a moving body reaches on each side of its centre. */
typedef struct {
    s16 left;
    s16 right;
    s16 near;
    s16 far;
} Reach_8004ECD0;

/* Slab shapes 0x50 to 0x5F: tests the position at 0x1F8000C0 against half a box, cut along its diagonal with the
   low x, high z half taken away. First shifts the box by the body's reach, toward the missing half (shape 0x55: away
   from it). When inside, leaves the box of the solid part at that row and column in scratchpad. Returns 0 outside;
   1 when the position before the move was already on the solid side of the slant; 2 when not. */
s32 func_8004ECD0(s16 *box, s32 kind) {
    s16 *position;
    s32 left;
    s32 right;
    s32 near;
    s32 far;
    s32 width;
    s32 depth;
    s32 edgeX;
    s32 edgeZ;
    s32 x;
    s32 z;
    s32 prevX;
    s32 prevZ;
    s32 result;

    if (kind != 0x55) {
        left = box[0] -= ((Reach_8004ECD0 *)0x1F800124)->right;
        right = box[1] += ((Reach_8004ECD0 *)0x1F800124)->left;
        near = box[2] += ((Reach_8004ECD0 *)0x1F800124)->far;
        far = box[3] -= ((Reach_8004ECD0 *)0x1F800124)->near;
    } else {
        left = box[0] += ((Reach_8004ECD0 *)0x1F800124)->right;
        right = box[1] -= ((Reach_8004ECD0 *)0x1F800124)->left;
        near = box[2] -= ((Reach_8004ECD0 *)0x1F800124)->far;
        far = box[3] += ((Reach_8004ECD0 *)0x1F800124)->near;
    }
    width = right - left;
    depth = far - near;
    position = (s16 *)0x1F8000C0;
    z = position[2];
    edgeX = left + (z - near) * width / depth - 4;
    if (edgeX < left) {
        edgeX = left;
    }
    x = position[0];
    edgeZ = near + (x - left) * depth / width + 4;
    if (far < edgeZ) {
        edgeZ = far;
    }
    if (edgeX < x && x < right && near < z && z < edgeZ) {
        *(s16 *)0x1F8000F0 = edgeX;
        *(s16 *)0x1F8000F8 = right;
        *(s16 *)0x1F8000F4 = near;
        *(s16 *)0x1F8000FC = edgeZ;
        prevZ = *(s16 *)0x1F8000CC;
        edgeX = left + (prevZ - near) * width / depth;
        prevX = *(s16 *)0x1F8000C8;
        edgeZ = near + (prevX - left) * depth / width;
        if (edgeX < prevX || prevZ < edgeZ) {
            result = 1;
        } else {
            result = 2;
        }
    } else {
        result = 0;
    }
    return result;
}

/* Slab shapes 0x60 to 0x6F: grows the box by the body's reach and tests the position at 0x1F8000C0 against the
   diamond in it. When inside, leaves in scratchpad the box of the diamond's extent at that row and column, and
   returns 1. The push-out has no case for these shapes, so they stop nothing there. */
s32 func_8004EF90(s16 *box) {
    typedef struct { s16 x, y, z, pad; } Pos_8004EF90;
    typedef struct { u16 x1, x0, z1, z0; } Margin_8004EF90;
#define PROBE_8004EF90 ((Pos_8004EF90 *)0x1F8000C0)
#define MARGIN_8004EF90 ((Margin_8004EF90 *)0x1F800124)
#define ABS_8004EF90(x) ((x) < 0 ? -(x) : (x))
    s32 x0, x1, z0, z1;
    s32 insetX, insetZ;

    x0 = box[0] -= MARGIN_8004EF90->x0;
    x1 = box[1] -= MARGIN_8004EF90->x1;
    z0 = box[2] -= MARGIN_8004EF90->z0;
    z1 = box[3] -= MARGIN_8004EF90->z1;
    insetX = ABS_8004EF90(z0 + (z1 - z0) / 2 - PROBE_8004EF90->z) * (x1 - x0) / (z1 - z0);
    insetZ = ABS_8004EF90(x0 + (x1 - x0) / 2 - PROBE_8004EF90->x) * (z1 - z0) / (x1 - x0);
    if (x0 + insetX < PROBE_8004EF90->x && PROBE_8004EF90->x < x1 - insetX && z0 + insetZ < PROBE_8004EF90->z
        && PROBE_8004EF90->z < z1 - insetZ) {
        *(s16 *)0x1F8000F0 = x0 + insetX;
        *(s16 *)0x1F8000F8 = x1 - insetX;
        *(s16 *)0x1F8000F4 = z0 + insetZ;
        *(s16 *)0x1F8000FC = z1 - insetZ;
        return 1;
    }
    return 0;
#undef PROBE_8004EF90
#undef MARGIN_8004EF90
#undef ABS_8004EF90
}

/* A point in world units, as the collision code keeps it in scratchpad RAM. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Point_8004F150;

#undef POSITION
#define POSITION ((Point_8004F150 *)0x1F8000C0)
#undef LOW
#define LOW ((Point_8004F150 *)0x1F8000F0)
#undef HIGH
#define HIGH ((Point_8004F150 *)0x1F8000F8)

/* How far a moving body reaches on each side of its centre. */
typedef struct {
    s16 left;
    s16 right;
    s16 near;
    s16 far;
} Reach_8004F150;

#define ABS_8004F150(value) ((value) < 0 ? -(value) : (value))

/* Slab shapes 0x70 to 0x7F: grows the box by the body's reach and tests the position at 0x1F8000C0 against an
   eight-sided shape inside it (two diamonds, each squeezed by the root of 2). When inside, leaves a slightly
   widened box round that row and column in scratchpad and returns 1. The low z side is limited the wrong way round:
   it goes back to the edge of the whole box when it is inside it. The push-out has no case for these shapes. */
s32 func_8004F150(s16 *box) {
    s32 left;
    s32 right;
    s32 near;
    s32 far;
    s32 x;
    s32 z;
    s32 insetX;
    s32 insetZ;
    /* The limits are copied before each test, as a clamp macro with its own locals would do. */
    s16 lowLimit;
    s16 highLimit;

    left = box[0] -= ((Reach_8004F150 *)0x1F800124)->right;
    right = box[1] -= ((Reach_8004F150 *)0x1F800124)->left;
    near = box[2] -= ((Reach_8004F150 *)0x1F800124)->far;
    far = box[3] -= ((Reach_8004F150 *)0x1F800124)->near;
    x = POSITION->x;
    if (left < x && x < right) {
        z = POSITION->z;
        if (near < z && z < far) {
            insetX = ABS_8004F150(near + (far - near) / 2 - POSITION->z) * (right - left) / (far - near) * 0x16A1 >> 12;
            insetZ = ABS_8004F150(left + (right - left) / 2 - POSITION->x) * (far - near) / (right - left) * 0x16A1 >> 12;
            if (left + insetX < POSITION->x && POSITION->x < right - insetX &&
                near + insetZ < POSITION->z && POSITION->z < far - insetZ) {
                LOW->x = left + insetX - ((right - left) * 0x35 >> 8);
                lowLimit = left;
                if (LOW->x < left) {
                    LOW->x = lowLimit;
                }
                HIGH->x = right - insetX + ((right - left) * 0x35 >> 8);
                highLimit = right;
                if (right < HIGH->x) {
                    HIGH->x = highLimit;
                }
                LOW->z = near + insetZ - ((far - near) * 0x35 >> 8);
                lowLimit = near;
                if (near < LOW->z) {
                    LOW->z = lowLimit;
                }
                HIGH->z = far - insetZ + ((far - near) * 0x35 >> 8);
                highLimit = far;
                if (far < HIGH->z) {
                    HIGH->z = highLimit;
                }
                return 1;
            }
        }
    }
    return 0;
}
#undef ABS_8004F150
#undef POSITION
#undef LOW
#undef HIGH

/* A point in world units, as the collision code keeps it in scratchpad RAM. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Point_8004F44C;

#undef POSITION
#define POSITION ((Point_8004F44C *)0x1F8000C0)
#undef MOVE
#define MOVE ((Point_8004F44C *)0x1F8000D0)
#undef LOW
#define LOW ((Point_8004F44C *)0x1F8000F0)
#undef HIGH
#define HIGH ((Point_8004F44C *)0x1F8000F8)
#undef DISTANCE
#define DISTANCE(value) ((value) < 0 ? -(value) : (value))

/* Pushes a body out of the box at 0x1F8000F0/F8 along one axis, using the smallest of the pushes that pass their
   side tests; with none, pushes out through the nearest side instead. Flags: 1 allow a vertical push; 2 vertical
   push goes to the low side; 0x10, 0x20, 0x40 skip the size limit for x, z, y. Returns 1 after an upward push. */
s32 func_8004F44C(Point_8004F44C *place, void *other, s32 flags) {
    s32 func_80050400();
    s32 func_80050808();
    s32 func_800508BC();
    s32 func_80050970();
    s32 func_80050A24();
    s32 func_80050A90();
    s32 func_80050B68();
    void func_80050B74();
    void func_80050BB4();
    s32 func_80050BF4();
    Point_8004F44C push;
    s32 hitX;
    s32 hitZ;
    s32 hitY;

    if (MOVE->x >= 0) {
        push.x = LOW->x - POSITION->x;
    } else {
        push.x = HIGH->x - POSITION->x;
    }
    if (MOVE->z >= 0) {
        push.z = LOW->z - POSITION->z;
    } else {
        push.z = HIGH->z - POSITION->z;
    }
    if (MOVE->y >= 0 || (flags & 2)) {
        push.y = LOW->y - POSITION->y;
    } else {
        push.y = HIGH->y - POSITION->y;
    }
    if (flags & 0x10) {
        hitX = func_80050A24(&push);
    } else {
        hitX = func_80050808(&push);
    }
    if (flags & 0x20) {
        hitZ = func_80050A90(&push);
    } else {
        hitZ = func_800508BC(&push);
    }
    if (flags & 0x40) {
        hitY = func_80050B68(&push);
    } else {
        hitY = func_80050970(&push) & flags;
    }
    if (!hitX && !hitZ && !hitY) {
        return func_80050400(place, other, flags);
    }
    if (!hitX) {
        if (hitZ && (!hitY || DISTANCE(push.y) > DISTANCE(push.z))) {
            place->z += push.z;
            *(s16 *)0x1F800110 = -push.z;
            func_80050BB4(&push);
        } else {
            place->y += push.y;
            *(s16 *)0x1F800102 = -push.y;
            return func_80050BF4(&push);
        }
    } else if (!hitZ) {
        if (!hitY || DISTANCE(push.y) > DISTANCE(push.x)) {
            place->x += push.x;
            *(s16 *)0x1F80010C = -push.x;
            func_80050B74(&push);
        } else {
            place->y += push.y;
            *(s16 *)0x1F800102 = -push.y;
            return func_80050BF4(&push);
        }
    } else if (hitY && DISTANCE(push.y) < (DISTANCE(push.x) < DISTANCE(push.z) ? DISTANCE(push.x) : DISTANCE(push.z))) {
        place->y += push.y;
        if (!(flags & 2)) {
            *(s16 *)0x1F800102 = -push.y;
        }
        return func_80050BF4(&push);
    } else if (DISTANCE(push.x) < DISTANCE(push.z)) {
        place->x += push.x;
        *(s16 *)0x1F80010C = *(s16 *)0x1F800100 = -push.x;
        func_80050B74(&push);
    } else {
        place->z += push.z;
        *(s16 *)0x1F800110 = *(s16 *)0x1F800104 = -push.z;
        func_80050BB4(&push);
    }
    return 0;
}
#undef POSITION
#undef MOVE
#undef LOW
#undef HIGH
#undef DISTANCE

/* A point in world units, as the collision code keeps it in scratchpad RAM. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Point_8004F8BC;

#undef POSITION
#define POSITION ((Point_8004F8BC *)0x1F8000C0)
#undef MOVE
#define MOVE ((Point_8004F8BC *)0x1F8000D0)
#undef LOW
#define LOW ((Point_8004F8BC *)0x1F8000F0)
#undef HIGH
#define HIGH ((Point_8004F8BC *)0x1F8000F8)
#undef DISTANCE
#define DISTANCE(value) ((value) < 0 ? -(value) : (value))

/* For blocks open to one side: pushes a body out along z (side 0 to the low end, else the high end), or vertically when that
   push passes its side test and is shorter. When neither push passes, takes the nearer end on each axis, uses the
   shorter of the two and moves the second position too. Returns 1 after an upward push. */
s32 func_8004F8BC(Point_8004F8BC *place, Point_8004F8BC *other, s32 side) {
    s32 func_80050A90();
    s32 func_80050AFC();
    void func_80050BB4();
    s32 func_80050BF4();
    Point_8004F8BC push;
    s32 hitZ;
    s32 hitY;

    if (side == 0) {
        push.z = LOW->z - POSITION->z;
    } else {
        push.z = HIGH->z - POSITION->z;
    }
    if (MOVE->y >= 0) {
        push.y = LOW->y - POSITION->y;
    } else {
        push.y = HIGH->y - POSITION->y;
    }
    hitZ = func_80050A90(&push);
    hitY = func_80050AFC(&push);
    if (hitZ || hitY) {
        if (hitY && DISTANCE(push.y) < DISTANCE(push.z)) {
            place->y += push.y;
            *(s16 *)0x1F800102 = -push.y;
            return func_80050BF4(&push);
        }
        place->z += push.z;
        *(s16 *)0x1F800104 = -push.z;
        func_80050BB4(&push);
    } else {
        if (DISTANCE(LOW->y - POSITION->y) < DISTANCE(HIGH->y - POSITION->y)) {
            push.y = LOW->y - POSITION->y;
        } else {
            push.y = HIGH->y - POSITION->y;
        }
        if (DISTANCE(LOW->z - POSITION->z) < DISTANCE(HIGH->z - POSITION->z)) {
            push.z = LOW->z - POSITION->z;
        } else {
            push.z = HIGH->z - POSITION->z;
        }
        if (DISTANCE(push.y) < DISTANCE(push.z)) {
            place->y += push.y;
            other->y += push.y;
            return func_80050BF4(&push);
        }
        place->z += push.z;
        other->z += push.z;
        func_80050BB4(&push);
    }
    return 0;
}
#undef POSITION
#undef MOVE
#undef LOW
#undef HIGH
#undef DISTANCE

/* A point in world units, as the collision code keeps it in scratchpad RAM. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Point_8004FBE8;

#undef POSITION
#define POSITION ((Point_8004FBE8 *)0x1F8000C0)
#undef MOVE
#define MOVE ((Point_8004FBE8 *)0x1F8000D0)
#undef LOW
#define LOW ((Point_8004FBE8 *)0x1F8000F0)
#undef HIGH
#define HIGH ((Point_8004FBE8 *)0x1F8000F8)
#undef DISTANCE
#define DISTANCE(value) ((value) < 0 ? -(value) : (value))

/* For blocks open to one side: pushes a body out along x (side 0 to the high end, else the low end), or vertically when that
   push passes its side test and is shorter. When neither push passes, takes the nearer end on each axis, uses the
   shorter of the two and moves the second position too. Returns 1 after an upward push. */
s32 func_8004FBE8(Point_8004FBE8 *place, Point_8004FBE8 *other, s32 side) {
    s32 func_80050A24();
    s32 func_80050AFC();
    void func_80050B74();
    s32 func_80050BF4();
    Point_8004FBE8 push;
    s32 hitX;
    s32 hitY;

    if (side != 0) {
        push.x = LOW->x - POSITION->x;
    } else {
        push.x = HIGH->x - POSITION->x;
    }
    if (MOVE->y >= 0) {
        push.y = LOW->y - POSITION->y;
    } else {
        push.y = HIGH->y - POSITION->y;
    }
    hitX = func_80050A24(&push);
    hitY = func_80050AFC(&push);
    if (hitX || hitY) {
        if (hitY && DISTANCE(push.y) < DISTANCE(push.x)) {
            place->y += push.y;
            *(s16 *)0x1F800102 = -push.y;
            return func_80050BF4(&push);
        }
        place->x += push.x;
        *(s16 *)0x1F800100 = -push.x;
        func_80050B74(&push);
    } else {
        if (DISTANCE(LOW->x - POSITION->x) < DISTANCE(HIGH->x - POSITION->x)) {
            push.x = LOW->x - POSITION->x;
        } else {
            push.x = HIGH->x - POSITION->x;
        }
        if (DISTANCE(LOW->y - POSITION->y) < DISTANCE(HIGH->y - POSITION->y)) {
            push.y = LOW->y - POSITION->y;
        } else {
            push.y = HIGH->y - POSITION->y;
        }
        if (DISTANCE(push.y) < DISTANCE(push.x)) {
            place->y += push.y;
            other->y += push.y;
            return func_80050BF4(&push);
        }
        place->x += push.x;
        other->x += push.x;
        func_80050B74(&push);
    }
    return 0;
}
#undef POSITION
#undef MOVE
#undef LOW
#undef HIGH
#undef DISTANCE

/* A point in world units, as the collision code keeps it in scratchpad RAM. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Point_8004FF14;

#undef POSITION
#define POSITION ((Point_8004FF14 *)0x1F8000C0)
#undef MOVE
#define MOVE ((Point_8004FF14 *)0x1F8000D0)
#undef LOW
#define LOW ((Point_8004FF14 *)0x1F8000F0)
#undef HIGH
#define HIGH ((Point_8004FF14 *)0x1F8000F8)
#undef DISTANCE
#define DISTANCE(value) ((value) < 0 ? -(value) : (value))

/* Pushes a body off the slanted face of a box with corner 0 to 3 cut off, at right angles to the slant, or
   vertically when that push is no longer than either horizontal one (and the body is moving vertically). Returns 1
   after a vertical push. */
s32 func_8004FF14(Point_8004FF14 *place, s32 corner) {
    void func_80050B74();
    void func_80050BB4();
    Point_8004FF14 push;
    s32 edgeX;
    s32 edgeZ;
    s32 gapX;
    s32 gapZ;
    s32 scaled;
    s32 product;
    s32 length;

    switch (corner) {
    case 0:
        edgeX = place->x - 4;
        gapX = HIGH->x - edgeX;
        edgeZ = place->z + 4;
        gapZ = LOW->z - edgeZ;
        break;
    case 1:
        edgeX = place->x + 4;
        gapX = LOW->x - edgeX;
        edgeZ = place->z + 4;
        gapZ = LOW->z - edgeZ;
        break;
    case 2:
        edgeX = place->x - 4;
        gapX = HIGH->x - edgeX;
        edgeZ = place->z - 4;
        gapZ = HIGH->z - edgeZ;
        break;
    case 3:
        edgeX = place->x + 4;
        gapX = LOW->x - edgeX;
        edgeZ = place->z - 4;
        gapZ = HIGH->z - edgeZ;
        break;
    default:
        return 0;
    }
    product = gapX * gapZ;
    length = gapX * gapX + gapZ * gapZ;
    /* The copy keeps gapZ in use until after length is known, which is what sets the registers here. */
    scaled = product * gapZ;
    gapZ = scaled;
    push.x = gapZ / length;
    push.z = product * gapX / length;
    if (MOVE->y > 0) {
        push.y = LOW->y - POSITION->y;
    } else {
        push.y = HIGH->y - POSITION->y;
    }
    if (MOVE->y == 0 || DISTANCE(push.x) < DISTANCE(push.y) || DISTANCE(push.z) < DISTANCE(push.y)) {
        place->x += push.x;
        place->z += push.z;
        *(s16 *)0x1F80010C = -push.x;
        *(s16 *)0x1F800110 = -push.z;
        func_80050B74(&push);
        func_80050BB4(&push);
        return 0;
    }
    place->y += push.y;
    *(u8 *)0x1F8000FF = 0x20;
    *(s16 *)0x1F800102 = -push.y;
    return 1;
}
#undef POSITION
#undef MOVE
#undef LOW
#undef HIGH
#undef DISTANCE

/* A point in world units, as the collision code keeps it in scratchpad RAM. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Point_800501E8;

#undef POSITION
#define POSITION ((Point_800501E8 *)0x1F8000C0)
#undef MOVE
#define MOVE ((Point_800501E8 *)0x1F8000D0)
#undef LOW
#define LOW ((Point_800501E8 *)0x1F8000F0)
#undef HIGH
#define HIGH ((Point_800501E8 *)0x1F8000F8)
#undef DISTANCE
#define DISTANCE(value) ((value) < 0 ? -(value) : (value))

/* For diagonal walls (corner 0 to 3): pushes a body at 45 degrees, x and z both by the smaller of its two
   distances to the box sides, or vertically when that is no longer than the x push. Returns 1 after a vertical
   push. */
s32 func_800501E8(Point_800501E8 *place, s32 corner) {
    void func_80050B74();
    void func_80050BB4();
    Point_800501E8 push;
    s32 gapX;
    s32 gapZ;
    s32 sizeX;
    s32 sizeZ;

    switch (corner) {
    case 0:
        gapX = HIGH->x - place->x;
        gapZ = LOW->z - place->z;
        break;
    case 1:
        gapX = LOW->x - place->x;
        gapZ = LOW->z - place->z;
        break;
    case 2:
        gapX = HIGH->x - place->x;
        gapZ = HIGH->z - place->z;
        break;
    case 3:
        gapX = LOW->x - place->x;
        gapZ = HIGH->z - place->z;
        break;
    default:
        return 0;
    }
    sizeX = DISTANCE(gapX);
    sizeZ = DISTANCE(gapZ);
    if (sizeZ < sizeX) {
        if (gapX <= 0) {
            push.x = -sizeZ;
        } else {
            push.x = sizeZ;
        }
        push.z = gapZ;
    } else {
        push.x = gapX;
        if (gapZ <= 0) {
            push.z = -sizeX;
        } else {
            push.z = sizeX;
        }
    }
    if (MOVE->y > 0) {
        push.y = LOW->y - POSITION->y;
    } else {
        push.y = HIGH->y - POSITION->y;
    }
    if (MOVE->y == 0 || DISTANCE(push.x) < DISTANCE(push.y)) {
        place->x += push.x;
        place->z += push.z;
        func_80050B74(&push);
        func_80050BB4(&push);
        return 0;
    }
    place->y += push.y;
    *(u8 *)0x1F8000FF = 0x20;
    *(s16 *)0x1F800102 = -push.y;
    return 1;
}
#undef POSITION
#undef MOVE
#undef LOW
#undef HIGH
#undef DISTANCE

/* A point in world units, as the collision code keeps it in scratchpad RAM. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Point_80050400;

#undef POSITION
#define POSITION ((Point_80050400 *)0x1F8000C0)
#undef MOVE
#define MOVE ((Point_80050400 *)0x1F8000D0)
#undef LOW
#define LOW ((Point_80050400 *)0x1F8000F0)
#undef HIGH
#define HIGH ((Point_80050400 *)0x1F8000F8)
#undef DISTANCE
#define DISTANCE(value) ((value) < 0 ? -(value) : (value))

/* Pushes a body out of the box through the nearest side and moves a second position with it. Flag 1 allows a
   vertical push, flag 2 makes it always go to the low side. The contact bits at 0x1F8000FF can rule out an axis.
   Returns 1 after an upward push. */
s32 func_80050400(Point_80050400 *place, Point_80050400 *other, s32 flags) {
    void func_80050B74();
    void func_80050BB4();
    s32 func_80050BF4();
    Point_80050400 push;

    if (DISTANCE(LOW->x - place->x) < DISTANCE(HIGH->x - place->x)) {
        push.x = LOW->x - place->x;
    } else {
        push.x = HIGH->x - place->x;
    }
    if (DISTANCE(LOW->z - place->z) < DISTANCE(HIGH->z - place->z)) {
        push.z = LOW->z - place->z;
    } else {
        push.z = HIGH->z - place->z;
    }
    if (flags & 2) {
        push.y = LOW->y - place->y;
    } else if (DISTANCE(LOW->y - place->y) < DISTANCE(HIGH->y - place->y)) {
        push.y = LOW->y - place->y;
    } else {
        push.y = HIGH->y - place->y;
    }
    if ((flags & 1) &&
        DISTANCE(push.y) < (DISTANCE(push.x) < DISTANCE(push.z) ? DISTANCE(push.x) : DISTANCE(push.z)) &&
        !(*(u8 *)0x1F8000FF & 0x30)) {
        place->y += push.y;
        other->y += push.y;
        *(s16 *)0x1F800102 = -push.y;
        return func_80050BF4(&push);
    }
    if (DISTANCE(push.x) <= DISTANCE(push.z) && !(*(u8 *)0x1F8000FF & 3)) {
        place->x += push.x;
        other->x += push.x;
        func_80050B74(&push);
    } else if (DISTANCE(push.x) >= DISTANCE(push.z) && !(*(u8 *)0x1F8000FF & 0xC)) {
        place->z += push.z;
        other->z += push.z;
        func_80050BB4(&push);
    } else if (DISTANCE(push.x) < DISTANCE(push.z)) {
        place->x += push.x;
        other->x += push.x;
        func_80050B74(&push);
    } else {
        place->z += push.z;
        other->z += push.z;
        func_80050BB4(&push);
    }
    return 0;
}
#undef POSITION
#undef MOVE
#undef LOW
#undef HIGH
#undef DISTANCE

/* Tests whether a push may be used on x: not longer than this frame's movement on x (which must not be 0) and not
   against the way an earlier contact pushed. 1 yes. */
s32 func_80050808(s16 *push) {
    s32 movement;
    s32 length;
    s32 tooLong;
    s32 result;

    movement = *(s16 *)0x1F8000D0;
    tooLong = 0;
    if (movement != 0) {
        length = *push;
        if (movement < 0) {
            movement = -movement;
        }
        if ((length >= 0 && movement < length) || (length < 0 && movement < -length)) {
            tooLong = 1;
        }
    } else {
        tooLong = 1;
    }
    result = tooLong ^ 1;
    if (result != 0) {
        if (*push > 0) {
            if (!(*(u8 *)0x1F8000FF & 2)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 1)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Tests whether a push may be used on z: not longer than this frame's movement on z (which must not be 0) and not
   against the way an earlier contact pushed. 1 yes. */
s32 func_800508BC(s16 push[2]) {
    s32 movement;
    s32 length;
    s32 tooLong;
    s32 result;

    movement = *(s16 *)0x1F8000D4;
    tooLong = 0;
    if (movement != 0) {
        length = push[2];
        if (movement < 0) {
            movement = -movement;
        }
        if ((length >= 0 && movement < length) || (length < 0 && movement < -length)) {
            tooLong = 1;
        }
    } else {
        tooLong = 1;
    }
    result = tooLong ^ 1;
    if (result != 0) {
        if (push[2] > 0) {
            if (!(*(u8 *)0x1F8000FF & 8)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 4)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Tests whether a push may be used on y: not longer than this frame's movement on y (which must not be 0) and not
   against the way an earlier contact pushed. 1 yes. */
s32 func_80050970(s16 push[1]) {
    s32 movement;
    s32 length;
    s32 tooLong;
    s32 result;

    movement = *(s16 *)0x1F8000D2;
    tooLong = 0;
    if (movement != 0) {
        length = push[1];
        if (movement < 0) {
            movement = -movement;
        }
        if ((length >= 0 && movement < length) || (length < 0 && movement < -length)) {
            tooLong = 1;
        }
    } else {
        tooLong = 1;
    }
    result = tooLong ^ 1;
    if (result != 0) {
        if (push[1] > 0) {
            if (!(*(u8 *)0x1F8000FF & 0x20)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 0x10)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Like func_80050808 but with no limit on the length: the body moved on x this frame and the push is not against
   the way an earlier contact pushed. 1 yes. */
s32 func_80050A24(s16 *push) {
    s32 result;

    result = *(s16 *)0x1F8000D0 != 0;
    if (result != 0) {
        if (*push > 0) {
            if (!(*(u8 *)0x1F8000FF & 2)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 1)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Like func_800508BC but with no limit on the length: the body moved on z this frame and the push is not against
   the way an earlier contact pushed. 1 yes. */
s32 func_80050A90(s16 push[2]) {
    s32 result;

    result = *(s16 *)0x1F8000D4 != 0;
    if (result != 0) {
        if (push[2] > 0) {
            if (!(*(u8 *)0x1F8000FF & 8)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 4)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Like func_80050970 but with no limit on the length: the body moved on y this frame and the push is not against
   the way an earlier contact pushed. 1 yes. */
s32 func_80050AFC(s16 push[1]) {
    s32 result;

    result = *(s16 *)0x1F8000D2 != 0;
    if (result != 0) {
        if (push[1] > 0) {
            if (!(*(u8 *)0x1F8000FF & 0x20)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 0x10)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

