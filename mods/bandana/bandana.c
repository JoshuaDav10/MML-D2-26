/* A red bandana with two long tails for Mega Man. Not part of the exact copy: tools/mod.py compiles this file into
   free memory and points the call that draws him here. See README.md in this folder.

   In many scenes the player is switched off and a stand-in, a copy of his body among the actors, is drawn in his place.
   His head has the same points and triangles there, so the same code dresses both: see WEARER.

   The band and its knot are fixed to the head. Each tail is a chain of points in the world: every frame a point keeps
   most of its speed, falls, is blown about a little, and is pulled back to its distance from the point before it.

   Unit: 1/8 of a world unit, which is one unit of his model. Points are kept in 1/16 of that. */

#include "common.h"
#include "rock_neo/player.h"

#define TAILS 2
#define POINTS 7          /* of one tail, the first one at the knot */
#define RING 12           /* corners of the band */
#define FINE 16
#define KEEP 14           /* sixteenths of its speed that a point keeps */
#define FALL 72           /* these three in 1/16 of a unit for each frame */
#define BREEZE 44         /* away from his back, always */
#define FLUTTER 56        /* sideways, at the end of a tail, when he runs */
#define CALM 4            /* sixteenths of that when he stands still */
#define FULL_WIND 48      /* moving this far in a frame gives the full flutter */
#define BAND_TOP -131     /* height of the band on the head; up is negative */
#define BAND_LOW -101
#define WIDE 23          /* half the width of a tail */
#define BACK 112          /* the tails stay this far behind the middle of his body */
#define JUMPED 1600       /* moved further than this in a frame: a door or a new scene */
#define RED 0xD8
#define GREEN 0x20
#define BLUE 0x1C

typedef struct { s16 x, y, z, pad; } SV;
typedef struct { s32 x, y, z; } LV;
typedef struct { LV now, before; } POINT;

/* What the game keeps in the scratchpad */
#define VIEW ((PLAYER_MATRIX *)0x1F800008)
#define PACKETS (*(u32 **)0x1F800070)
#define FRAME (*(u16 *)0x1F800002)
#define SHADE (*(u32 *)0x1F8000E0)
#define TINT (*(u32 *)0x1F8000E4) /* color he is drawn with; 0x80 is plain */
/* For close shots the game doubles the world once or twice, so that small steps show. Joints, places of joints and the
   view are then that much bigger; the place of an object is not. */
#define BIGGER (*(u8 *)0x1F800074)
extern s32 Debug_text_rainbow_start;
#define NEAREST ((&Debug_text_rainbow_start)[0x81]) /* depth of the first entry of his ordering table */

void Pl_model_draw(PL_WORK *, u32 *);
void Actor_model_draw(u8 *);
void Actor_model_draw_unclipped(u8 *);
s32 rsin(s32);
s32 rcos(s32);
s32 SquareRoot0(s32);

#define load_matrix(m)                                                         \
    __asm__ volatile("lw $12, 0(%0)\nlw $13, 4(%0)\nctc2 $12, $0\nctc2 $13, $1\n" \
                     "lw $12, 8(%0)\nlw $13, 12(%0)\nlw $14, 16(%0)\n"         \
                     "ctc2 $12, $2\nctc2 $13, $3\nctc2 $14, $4\n"              \
                     "lw $12, 20(%0)\nlw $13, 24(%0)\nlw $14, 28(%0)\n"        \
                     "ctc2 $12, $5\nctc2 $13, $6\nctc2 $14, $7"                \
                     : : "r"(m) : "$12", "$13", "$14")
#define project(v, xy, z)                                                      \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\nnop\nnop\n.word 0x4A180001\n" \
                     "swc2 $14, 0(%1)\nswc2 $19, 0(%2)" : : "r"(v), "r"(xy), "r"(z) : "memory")

/* Later in the game he wears a helmet. It replaces the first piece of his head, which has another number of triangles. */
#define HAIR_TRIANGLES 68
extern u8 *Obj_draw_tbl[];
#define HELMET (Obj_draw_tbl[8][0] != HAIR_TRIANGLES)
s32 Band_helmet = 0;

/* The item in the pause menu, and with it the one answer to "does he wear it": Band_on. */
#include "item.inc"

/* A body that wears the band. For the player and the stand-in the joints have the same form: part 0 is the chest, 1 the head. */
typedef struct {
    s32 x, y, z;
    PLAYER_MATRIX *part_matrix;
    PLAYER_SPOT *part_pos;
    s32 airborne;
    s32 ready, frame;
    s32 wind;  /* 0 standing still to 0x1000 running; follows his speed slowly */
    s32 phase; /* how far the flutter has come; runs slower when it is calm */
    POINT tail[TAILS][POINTS];
} WEARER;
WEARER Band_player = { 0 };
WEARER Band_stand_in = { 0 };
u8 *Band_stand_in_head = 0; /* the head of the stand-in that is being drawn, 0 for the player */

/* The drawing order that is in use: his own small one, or the main one, which is half as fine. */
s32 Band_order_near = 0; /* depth of its first entry */
s32 Band_order_half = 0;
s32 Band_order_last = 0;

/* The band, going round from the forehead over his left: how far from the middle of the head, without and with the
   helmet. The hair is thicker above it than below. After a change here, make tufts.inc again: tufts.py. */
s16 Band_top[2][RING] = {
    { 97, 104, 122, 107, 113, 125, 141, 125, 113, 107, 122, 104 },
    { 151, 144, 141, 126, 133, 151, 177, 151, 133, 126, 141, 144 },
};
s16 Band_low[2][RING] = {
    { 100, 97, 107, 108, 119, 121, 137, 121, 119, 108, 107, 97 },
    { 152, 141, 139, 129, 148, 150, 168, 150, 148, 129, 139, 141 },
};
#define HELMET_UP 13   /* the band and knot sit this much higher on the helmet */
#define HELMET_BACK 36 /* and the knot this much further back */
/* Where each of the twelve pieces of the band went in the drawing order; NOWHERE when it faces away. */
#define NOWHERE 0x7FFF
s32 Band_place[RING] = { 0 };

/* The tufts of hair that reach out past the band. They belong to long triangles that start far back, so the game files
   them behind it. tufts.inc lists only the parts outside the band, cut off where they pass through it, and those are drawn
   once more in front. Each corner is a mix of the corners of the face it was cut from: three weights, 255 together. */
typedef struct { u8 face, half, side, mix[3][3]; } TUFT; /* half: 0 a triangle, 1 and 2 the halves of a quad */
TUFT Band_tufts[] = {
#include "tufts.inc"
};
#define TUFTS (sizeof(Band_tufts) / sizeof(Band_tufts[0]))
u8 Band_halves[3][3] = { { 0, 1, 2 }, { 0, 1, 2 }, { 1, 3, 2 } };

/* The knot: a small block behind it, the back face first */
SV Band_knot[8] = {
    { -15, -124, 160 }, { 15, -124, 160 }, { -13, -92, 158 }, { 13, -92, 158 },
    { -20, -122, 130 }, { 20, -122, 130 }, { -18, -92, 126 }, { 18, -92, 126 },
};
u8 Band_knot_faces[5][4] = { { 1, 0, 3, 2 }, { 0, 4, 2, 6 }, { 5, 1, 7, 3 }, { 5, 4, 1, 0 }, { 3, 2, 7, 6 } };
s16 Band_segment[TAILS] = { 58, 50 };

/* Points on the screen, filled before the quads are made */
typedef struct { s16 x, y; } XY;
XY Band_xy[POINTS * 2] = { { 0 } };
s32 Band_z[POINTS * 2] = { 0 };

/* A point fixed to a part of the body, from his feet. */
void Band_on_part(WEARER *pl, s32 part, SV *from, SV *to) {
    s16 (*m)[3] = pl->part_matrix[part].m;
    PLAYER_SPOT *at = &pl->part_pos[part];
    s32 x = from->x, y = from->y, z = from->z; /* `to` may be `from` */

    to->x = ((m[0][0] * x + m[0][1] * y + m[0][2] * z) >> (9 + BIGGER)) + (at->x * 8 >> BIGGER) - pl->x * 8;
    to->y = ((m[1][0] * x + m[1][1] * y + m[1][2] * z) >> (9 + BIGGER)) + (at->y * 8 >> BIGGER) - pl->y * 8;
    to->z = ((m[2][0] * x + m[2][1] * y + m[2][2] * z) >> (9 + BIGGER)) + (at->z * 8 >> BIGGER) - pl->z * 8;
}

/* His view matrix for points in units of 1/8 counted from his feet. */
void Band_view(WEARER *pl) {
    PLAYER_MATRIX m;
    s32 i, k;

    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++) {
            m.m[i][k] = ((VIEW->m[i][k] << BIGGER) + 4) >> 3;
        }
        m.t[i] = VIEW->t[i] + ((VIEW->m[i][0] * pl->x + VIEW->m[i][1] * pl->y + VIEW->m[i][2] * pl->z) >> (12 - BIGGER));
    }
    load_matrix(&m);
}

u32 Band_color(s32 light) {
    u32 tint = TINT;
    s32 r = (RED * light >> 8) * (tint & 0xFF) >> 7;
    s32 g = (GREEN * light >> 8) * (tint >> 8 & 0xFF) >> 7;
    s32 b = (BLUE * light >> 8) * (tint >> 16 & 0xFF) >> 7;

    if (r > 0xFF) {
        r = 0xFF;
    }
    if (g > 0xFF) {
        g = 0xFF;
    }
    if (b > 0xFF) {
        b = 0xFF;
    }
    return r | g << 8 | b << 16;
}

/* One quad of the projected points a, b (one edge) and c, d (the opposite one). `closer` moves it forward in the
   drawing order. Returns its place in that order. A quad seen from behind is left out, unless it is `thin`. */
s32 Band_quad(u32 *order, s32 a, s32 b, s32 c, s32 d, s32 light, s32 light2, s32 closer, s32 thin) {
    XY *p = Band_xy;
    u32 *q = PACKETS;
    s32 *z = Band_z;
    s32 at, area;

    if (z[a] < 0x60 || z[b] < 0x60 || z[c] < 0x60 || z[d] < 0x60) {
        return NOWHERE; /* behind the camera or nearly in it */
    }
    area = (p[b].x - p[a].x) * (p[c].y - p[a].y) - (p[c].x - p[a].x) * (p[b].y - p[a].y);
    if (area <= 0 && !thin) {
        return NOWHERE;
    }
    at = ((z[a] + z[b] + z[c] + z[d] - (closer * 4 << BIGGER)) >> (4 + Band_order_half)) - Band_order_near;
    if (at < 0 || at > Band_order_last) {
        return NOWHERE;
    }
    q[1] = Band_color(light) | 0x38000000 | (TINT & 0x2000000);
    q[3] = Band_color(light);
    q[5] = q[7] = Band_color(light2);
    q[2] = *(u32 *)&p[a];
    q[4] = *(u32 *)&p[b];
    q[6] = *(u32 *)&p[c];
    q[8] = *(u32 *)&p[d];
    q[0] = 0x08000000 | (order[at] & 0xFFFFFF);
    order[at] = (u32)q & 0xFFFFFF;
    PACKETS = q + 9;
    return at;
}

void Band_head(WEARER *pl, u32 *order) {
    SV local, point;
    s32 i, next, angle, light;

    /* Two rows of corners do not fit in the points of a tail, so the ring is made one side at a time. */
    for (i = 0; i <= RING; i++) {
        angle = (i % RING) * 0x1000 / RING;
        next = i & 1;
        /* higher at the forehead than at the back */
        local.x = rsin(angle) * Band_top[Band_helmet][i % RING] >> 12;
        local.z = -rcos(angle) * Band_top[Band_helmet][i % RING] >> 12;
        local.y = BAND_TOP - Band_helmet * HELMET_UP + local.z * 22 / 256;
        Band_on_part(pl, 1, &local, &point);
        project(&point, &Band_xy[next], &Band_z[next]);
        local.x = rsin(angle) * Band_low[Band_helmet][i % RING] >> 12;
        local.z = -rcos(angle) * Band_low[Band_helmet][i % RING] >> 12;
        local.y = BAND_LOW - Band_helmet * HELMET_UP + local.z * 22 / 256;
        Band_on_part(pl, 1, &local, &point);
        project(&point, &Band_xy[next + 2], &Band_z[next + 2]);
        if (i) {
            light = 0xE0 + (rcos(angle - 0x1000 / RING / 2) >> 7); /* a little darker behind */
            Band_place[i - 1] = Band_quad(order, next ^ 1, next, (next ^ 1) + 2, next + 2, light, light - 0x28, 14, 0);
        }
    }
    for (i = 0; i < 8; i++) {
        local = Band_knot[i];
        local.y -= Band_helmet * HELMET_UP;
        local.z += Band_helmet * HELMET_BACK;
        Band_on_part(pl, 1, &local, &point);
        project(&point, &Band_xy[i], &Band_z[i]);
    }
    for (i = 0; i < 5; i++) {
        u8 *f = Band_knot_faces[i];

        light = i == 0 ? 0x100 : i == 3 ? 0xF0 : 0xB0;
        Band_quad(order, f[0], f[1], f[2], f[3], light, light - 0x20, 16, 0);
    }
}

/* Draws the tufts over the band. Seen from outside its piece of the band a tuft is always in front of the whole band, and
   seen from the other side it never is, so it is enough to know whether that piece was drawn. */
void Band_tufts_draw(WEARER *pl, u32 *order) {
    typedef struct { u8 tris, quads, points, pad; u8 *tri; u8 *quad; SV *at; } MESH;
    typedef struct { u8 tris, quads, points, pad; u8 *tri; u8 *quad; u32 texture; SV *at; } SMALL_MESH; /* of actors */
    MESH *hair = (MESH *)Obj_draw_tbl[8];
    SMALL_MESH *small = (SMALL_MESH *)Band_stand_in_head;
    SV *points = small ? small->at : hair->at;
    SV point;
    s32 i, j, k, at, area;

    for (i = 0; i < TUFTS; i++) {
        TUFT *tuft = &Band_tufts[i];
        u8 *pick = Band_halves[tuft->half];
        u8 *face, *corner, *uvs;
        u32 *q;
        u32 texture, code;
        s32 step; /* between the picture points of two corners */

        if (Band_place[tuft->side] == NOWHERE) {
            continue; /* on the far side of his head */
        }
        at = NOWHERE;
        for (k = -2; k <= 2; k++) {
            j = Band_place[(tuft->side + k + RING) % RING];
            if (j < at) {
                at = j;
            }
        }
        if (at == 0) {
            continue;
        }
        at--; /* one place nearer than the nearest piece around it */
        if (small) {
            face = (tuft->half ? small->quad : small->tri) + tuft->face * 12;
            corner = face + 8;
            uvs = face;
            step = 2;
            texture = small->texture;
            code = 0;
        } else {
            u32 *packet; /* the finished triangle, which the game copies when it draws the player */

            if (tuft->half) {
                face = hair->quad + tuft->face * 0x54;
                corner = face + 0x50;
                packet = (u32 *)(face + *(u8 *)0x1F800000 * 0x28);
            } else {
                face = hair->tri + tuft->face * 0x44;
                corner = face + 0x40;
                packet = (u32 *)(face + *(u8 *)0x1F800000 * 0x20);
            }
            uvs = (u8 *)&packet[3];
            step = 8;
            texture = (packet[3] & 0xFFFF0000) | packet[5] >> 16;
            code = packet[1] & 0x1000000;
        }
        q = PACKETS;
        for (k = 0; k < 3; k++) {
            s32 x = 0, y = 0, z = 0, u = 0, v = 0;

            for (j = 0; j < 3; j++) {
                SV *c = &points[corner[pick[j]]];
                u8 *uv = uvs + pick[j] * step;
                s32 mix = tuft->mix[k][j];

                x += c->x * mix;
                y += c->y * mix;
                z += c->z * mix;
                u += uv[0] * mix;
                v += uv[1] * mix;
            }
            point.x = x / 255;
            point.y = y / 255;
            point.z = z / 255;
            Band_on_part(pl, 1, &point, &point);
            project(&point, &Band_xy[k], &Band_z[k]);
            if (Band_z[k] < 0x60) {
                break;
            }
            q[2 + k * 2] = *(u32 *)&Band_xy[k];
            q[3 + k * 2] = (v / 255) << 8 | u / 255;
        }
        area = (Band_xy[1].x - Band_xy[0].x) * (Band_xy[2].y - Band_xy[0].y) -
               (Band_xy[2].x - Band_xy[0].x) * (Band_xy[1].y - Band_xy[0].y);
        if (k < 3 || area <= 0) {
            continue;
        }
        q[1] = 0x24000000 | code | (TINT & 0x2FFFFFF);
        /* the first two corners carry the color table, paler for far things, and the texture page */
        q[3] |= (texture & 0xFFF80000) | SHADE;
        q[5] |= texture << 16 | 0x200000;
        q[0] = 0x07000000 | (order[at] & 0xFFFFFF);
        order[at] = (u32)q & 0xFFFFFF;
        PACKETS = q + 8;
    }
}

/* Pulls `p` to `far` from `from`. */
void Band_pull(LV *p, LV *from, s32 far) {
    s32 x = p->x - from->x, y = p->y - from->y, z = p->z - from->z;
    s32 is = SquareRoot0(x * x + y * y + z * z);

    if (is == 0) {
        p->y = from->y + far;
        return;
    }
    p->x = from->x + x * far / is;
    p->y = from->y + y * far / is;
    p->z = from->z + z * far / is;
}

void Band_move(WEARER *pl, s32 t, LV *knot, s32 reset) {
    POINT *p = pl->tail[t];
    s16 (*m)[3] = pl->part_matrix[0].m; /* 512 is 1; the third column points out of his back */
    PLAYER_SPOT *body = &pl->part_pos[0];
    s32 far = Band_segment[t] * FINE;
    s32 one = 9 + BIGGER; /* `m` holds 1 as 1 << one */
    s32 turned = one + 2;
    s32 i, blow, side, behind;
    s32 flutter = (FLUTTER * CALM + ((FLUTTER * (16 - CALM) * pl->wind) >> 12)) >> 4;
    LV old;

    p->before = p->now;
    p->now = *knot;
    for (i = 1; i < POINTS; i++) {
        p++;
        if (reset) {
            p->now.x = p[-1].now.x + (m[0][2] * far >> turned);
            p->now.y = p[-1].now.y + far;
            p->now.z = p[-1].now.z + (m[2][2] * far >> turned);
            p->before = p->now;
        }
        old = p->now;
        blow = BREEZE + (rsin((pl->phase >> 2) + t * 0x300 - i * 0x90) * BREEZE >> 13);
        side = (rsin(pl->phase + (pl->phase >> 3) * t - i * 0x2A0 + t * 0x700) * flutter >> 12) * i / (POINTS - 1);
        p->now.x += ((old.x - p->before.x) * KEEP >> 4) + ((m[0][2] * blow + m[0][0] * side) >> one);
        p->now.y += ((old.y - p->before.y) * KEEP >> 4) + FALL;
        p->now.z += ((old.z - p->before.z) * KEEP >> 4) + ((m[2][2] * blow + m[2][0] * side) >> one);
        Band_pull(&p->now, &p[-1].now, far);
        /* keep it out of his back, and off the floor */
        behind = ((p->now.x - (body->x * 8 * FINE >> BIGGER)) * m[0][2] + (p->now.y - (body->y * 8 * FINE >> BIGGER)) * m[1][2] +
                  (p->now.z - (body->z * 8 * FINE >> BIGGER)) * m[2][2]) >> one;
        if (behind < BACK * FINE) {
            behind = BACK * FINE - behind;
            p->now.x += m[0][2] * behind >> one;
            p->now.y += m[1][2] * behind >> one;
            p->now.z += m[2][2] * behind >> one;
            Band_pull(&p->now, &p[-1].now, far);
        }
        if (!pl->airborne && p->now.y > (pl->y * 8 - 8) * FINE) {
            p->now.y = (pl->y * 8 - 8) * FINE;
        }
        p->before = old;
    }
}

/* The ribbon is made on the screen: always as wide as it would be seen from its flat side, less where it twists. Real
   edges would vanish whenever they point at the camera. */
void Band_tail_draw(WEARER *pl, u32 *order, s32 t) {
    POINT *p = pl->tail[t];
    SV at;
    XY middle[POINTS];
    s32 light[POINTS];
    s32 i, half, twist, x, y, z, len;

    for (i = 0; i < POINTS; i++) {
        at.x = p[i].now.x / FINE - pl->x * 8;
        at.y = p[i].now.y / FINE - pl->y * 8;
        at.z = p[i].now.z / FINE - pl->z * 8;
        project(&at, &middle[i], &Band_z[i * 2]);
        Band_z[i * 2 + 1] = Band_z[i * 2];
    }
    for (i = 0; i < POINTS; i++) {
        XY *from = &middle[i ? i - 1 : 0], *to = &middle[i < POINTS - 1 ? i + 1 : i];

        x = to->x - from->x;
        y = to->y - from->y;
        len = SquareRoot0(x * x + y * y);
        if (len == 0) {
            y = len = 1;
        }
        twist = rsin((pl->phase * 3 >> 2) - i * 0x2C0 + t * 0x600);
        light[i] = 0xD0 + (twist >> 6);
        half = (i == 0 ? 9 : WIDE - i) * (0x3400 + twist) >> 14;
        z = Band_z[i * 2] < 0x40 ? 0x40 : Band_z[i * 2];
        half = half * ((384 * 16 / 8) << BIGGER) / z; /* in 1/16 of a dot; 384 is the distance of the screen */
        if (half < 12) {
            half = 12;
        }
        x = x * half / len;
        y = y * half / len;
        Band_xy[i * 2].x = middle[i].x + ((y + 8) >> 4);
        Band_xy[i * 2].y = middle[i].y - ((x + 8) >> 4);
        Band_xy[i * 2 + 1].x = middle[i].x - ((y + 8) >> 4);
        Band_xy[i * 2 + 1].y = middle[i].y + ((x + 8) >> 4);
        if (Band_xy[i * 2].x == Band_xy[i * 2 + 1].x && Band_xy[i * 2].y == Band_xy[i * 2 + 1].y) {
            Band_xy[i * 2 + 1].x++;
        }
    }
    for (i = 0; i < POINTS - 1; i++) {
        Band_quad(order, i * 2, i * 2 + 1, i * 2 + 2, i * 2 + 3, light[i], light[i + 1], 4, 1);
    }
}

/* Moves and draws the band on a body that was drawn just now. */
void Band_wear(WEARER *pl, u32 *order) {
    static SV knot_at[TAILS] = { { -8, -100, 156, 0 }, { 8, -100, 156, 0 } };
    LV knot[TAILS];
    SV point;
    s32 t, x, y, z, reset, passed;

    if (!Band_on) {
        pl->ready = 0; /* the tails start afresh when he puts it on again */
        return;
    }
    for (t = 0; t < TAILS; t++) {
        point = knot_at[t];
        point.y -= Band_helmet * HELMET_UP;
        point.z += Band_helmet * HELMET_BACK;
        Band_on_part(pl, 1, &point, &point);
        knot[t].x = (point.x + pl->x * 8) * FINE;
        knot[t].y = (point.y + pl->y * 8) * FINE;
        knot[t].z = (point.z + pl->z * 8) * FINE;
    }
    x = (knot[0].x - pl->tail[0][0].now.x) / FINE;
    y = (knot[0].y - pl->tail[0][0].now.y) / FINE;
    z = (knot[0].z - pl->tail[0][0].now.z) / FINE;
    passed = (FRAME - pl->frame) & 0xFFFF;
    reset = !pl->ready || passed > 30 || x > JUMPED || x < -JUMPED || y > JUMPED || y < -JUMPED || z > JUMPED ||
            z < -JUMPED;
    pl->frame = FRAME;
    pl->ready = 1;
    if (passed || reset) {
        s32 moved = (x < 0 ? -x : x) + (y < 0 ? -y : y) + (z < 0 ? -z : z);

        if (reset) {
            moved = 0;
        } else if (moved > FULL_WIND) {
            moved = FULL_WIND;
        }
        pl->wind += (moved * 0x1000 / FULL_WIND - pl->wind) >> 3;
        pl->phase += 0x30 + (0x6C * pl->wind >> 12); /* a third of the speed when he stands still */
        for (t = 0; t < TAILS; t++) {
            Band_move(pl, t, &knot[t], reset);
        }
    }
    Band_view(pl);
    Band_head(pl, order);
    if (!Band_helmet) {
        Band_tufts_draw(pl, order);
    }
    for (t = 0; t < TAILS; t++) {
        Band_tail_draw(pl, order, t);
    }
}

/* In place of the call that draws the player. */
void Mod_band_draw(PL_WORK *pl, u32 *order) {
    WEARER *w = &Band_player;

    Pl_model_draw(pl, order);
    w->x = pl->x;
    w->y = pl->y;
    w->z = pl->z;
    w->part_matrix = pl->part_matrix;
    w->part_pos = pl->part_pos;
    w->airborne = pl->airborne;
    Band_stand_in_head = 0;
    Band_helmet = HELMET;
    Band_order_near = NEAREST;
    Band_order_half = 0;
    Band_order_last = 0x1FF;
    Band_wear(w, order);
}

/* After an actor was drawn: is it a stand-in for him? Then it gets the band too. Scenes never show him with the helmet.
   His head is known by its numbers of triangles, quads and points, and by the tip of the big tuft, which is point 40. */
void Band_actor(u8 *actor) {
    typedef struct { u8 tris, quads, points, pad; u8 *tri; u8 *quad; u32 texture; SV *at; } SMALL_MESH;
    WEARER *w = &Band_stand_in;
    SMALL_MESH *head;
    SV *at = (SV *)(actor + 0x14);

    if (!(actor[6] & 0x80) || (s8)actor[0xF9] < 2 || (s8)actor[0xFF] < 0) {
        return; /* not in view, or without a second part */
    }
    head = (SMALL_MESH *)(*(u8 **)(*(u8 **)(actor + 0x88) + 0x70) + 0x14) + actor[0xFC];
    if (head->tris != HAIR_TRIANGLES || head->quads != 18 || head->points != 65 || head->at[40].x != 110 ||
        head->at[40].y != -133 || head->at[40].z != -186) {
        return;
    }
    w->x = at->x;
    w->y = at->y;
    w->z = at->z;
    w->part_matrix = (PLAYER_MATRIX *)(actor + ((actor[1] & 0xE0) == 0x40 ? 0x240 : 0x1E8));
    w->part_pos = (PLAYER_SPOT *)(actor + 0x180);
    Band_stand_in_head = (u8 *)head;
    Band_helmet = 0;
    Band_order_near = 0;
    Band_order_half = 1;
    Band_order_last = 0xFFF;
    Band_wear(w, *(u32 **)0x1F80003C);
}

/* In place of the calls that draw the actors: one for stage 0x17, one for all others. */
void Mod_band_actor_draw(u8 *actor) {
    Actor_model_draw(actor);
    Band_actor(actor);
}

void Mod_band_actor_draw_unclipped(u8 *actor) {
    Actor_model_draw_unclipped(actor);
    Band_actor(actor);
}
