#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
/* State 0 of a title screen actor: sets up its model and scale, picks its motion
   script (set actor[0xC], entry actor[3]) and runs the first update. With no
   script it goes to state 2, which frees it. */
void Title_actor_init(ACTOR00_TITLE_WORK *actor, TITLE_MOTION *work)
{
    extern void Obj_model_set();
    extern void Title_actor_update();
    extern u8 Title_actor_body_box[];
    extern s32 *Title_actor_script_tbl[];
    s32 script;

    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x04000400;
    *(s32 *)&actor->scale_z = 0x42100400;
    actor->body_box = Title_actor_body_box;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->accel_x = 0;
    *(s32 *)&actor->accel_z = 0;
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    actor->examine_box = 0;
    script = Title_actor_script_tbl[actor->script_set][actor->variant];
    work->script = script;
    if (script == 0) {
        actor->mode = 2;
        return;
    }
    work->script_pos = 0;
    work->wait_frames = 0;
    work->turn_rate = 0;
    work->move_direct = 0;
    actor->anim_no = 0xFF;
    work->face_no = 0xFF;
    work->grow_x = 0;
    work->grow_y = 0;
    work->grow_z = 0;
    actor->mode++;
    Title_actor_update(actor, work);
}

typedef struct {
    s16 x, y, z, w;
} Vec_80014BCC;

typedef struct {
    s32 x, y, z, w;
} Fixed_80014BCC;

typedef struct {
    u8 pad00[8];
    s8 state;
    u8 pad09[4];
    s8 soundOn;
    s8 sound;
    s8 soundTimer;
    u8 pad10[4];
    Vec_80014BCC pos;
    Fixed_80014BCC fixed;
    Vec_80014BCC oldPos;
    Fixed_80014BCC oldFixed;
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ, pad52;
    Vec_80014BCC angle;
    Vec_80014BCC oldAngle;
    u8 pad64[0xAC - 0x64];
    u8 action;
    u8 oldAction;
    u8 padAE[0x110 - 0xAE];
    u8 face;
    u8 pad111[0x158 - 0x111];
    s16 scaleX, scaleY, scaleZ;
} Actor_80014BCC;

typedef struct {
    s16 *script;
    u16 pos;
    s16 wait;
    s16 turn;
    s16 growX, growY, growZ;
    u8 pad10[2];
    u8 direct;
    u8 face;
    u8 oldFace;
} Work_80014BCC;

/* Reads a title actor's motion script up to the next wait (0, frames). Other
   commands set position, speed, acceleration, facing, turn rate, animation,
   face, sound or scale, jump, or free the actor. */
void Title_actor_script_step(Actor_80014BCC *actor, Work_80014BCC *work) {
    while (work->script[work->pos] != 0) {
        switch ((s16)(work->script[work->pos] - 1)) {
        case 0:
            actor->pos.x = work->script[work->pos + 1];
            actor->pos.y = work->script[work->pos + 2];
            actor->pos.z = work->script[work->pos + 3];
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            work->pos += 4;
            break;
        case 1:
            actor->pos.x = work->script[work->pos + 1];
            actor->fixed.x = actor->pos.x << 16;
            work->pos += 2;
            break;
        case 2:
            actor->pos.y = work->script[work->pos + 1];
            actor->fixed.y = actor->pos.y << 16;
            work->pos += 2;
            break;
        case 3:
            actor->pos.z = work->script[work->pos + 1];
            actor->fixed.z = actor->pos.z << 16;
            work->pos += 2;
            break;
        case 4:
            actor->action = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 5:
            actor->speedX = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 6:
            actor->accelX = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 7:
            actor->speedY = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 8:
            actor->accelY = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 9:
            actor->speedZ = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 10:
            actor->accelZ = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 11:
            actor->angle.y = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 12:
            work->turn = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 13:
            work->face = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 14:
            work->direct = 0;
            work->pos++;
            break;
        case 15:
            work->direct = 1;
            work->pos++;
            break;
        case 16:
            actor->soundOn = 1;
            actor->sound = work->script[work->pos + 1];
            actor->soundTimer = 0;
            work->pos += 2;
            break;
        case 17:
            actor->soundOn = 0;
            work->pos++;
            break;
        case 18:
            actor->scaleX = work->script[work->pos + 1];
            actor->scaleY = work->script[work->pos + 2];
            actor->scaleZ = work->script[work->pos + 3];
            work->pos += 4;
            break;
        case 19:
            actor->scaleX = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 20:
            actor->scaleY = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 21:
            actor->scaleZ = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 22:
            work->growX = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 23:
            work->growY = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 24:
            work->growZ = work->script[work->pos + 1];
            work->pos += 2;
            break;
        case 26:
            actor->state = 2;
            return;
        case 25:
            work->pos = work->script[work->pos + 1];
            break;
        }
    }
    work->wait = work->script[work->pos + 1] - 1;
    work->pos += 2;
}

typedef struct {
    s16 x, y, z, w;
} Vec_800150E0;

typedef struct {
    s32 x, y, z, w;
} Fixed_800150E0;

typedef struct {
    u8 pad00[8];
    s8 state;
    u8 pad09[4];
    s8 soundOn;
    s8 sound;
    s8 soundTimer;
    u8 pad10[4];
    Vec_800150E0 pos;
    Fixed_800150E0 fixed;
    Vec_800150E0 oldPos;
    Fixed_800150E0 oldFixed;
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ, pad52;
    Vec_800150E0 angle;
    Vec_800150E0 oldAngle;
    u8 pad64[0xAC - 0x64];
    u8 action;
    u8 oldAction;
    u8 padAE[0x110 - 0xAE];
    u8 face;
    u8 pad111[0x158 - 0x111];
    s16 scaleX, scaleY, scaleZ;
} Actor_800150E0;

typedef struct {
    s16 *script;
    u16 pos;
    s16 wait;
    s16 turn;
    s16 growX, growY, growZ;
    u8 pad10[2];
    u8 direct;
    u8 face;
    u8 oldFace;
} Work_800150E0;

/* State 1 of a title screen actor, once a frame: runs its script when the wait
   is over, moves, turns and scales it, plays its sound and steps or changes its
   animation. Speeds are in 1/16 of a position unit. */
void Title_actor_update(Actor_800150E0 *actor, Work_800150E0 *work) {
    void Sound_call(s32, s32, s32);
    void Title_actor_script_step();
    void Obj_move_by_heading(void *, s16, s16, s16);
    void Obj_anim_set();
    void Obj_anim_step();

    actor->oldAction = actor->action;
    work->oldFace = work->face;
    actor->oldPos = actor->pos;
    actor->oldFixed = actor->fixed;
    actor->oldAngle = actor->angle;
    if (work->wait == 0) {
        Title_actor_script_step(actor, work);
    } else {
        work->wait--;
    }
    actor->speedX += actor->accelX;
    actor->speedY += actor->accelY;
    actor->speedZ += actor->accelZ;
    if (work->direct != 0) {
        actor->fixed.x += actor->speedX << 12;
        actor->fixed.y += actor->speedY << 12;
        actor->fixed.z += actor->speedZ << 12;
        actor->pos.x = actor->fixed.x >> 16;
        actor->pos.y = actor->fixed.y >> 16;
        actor->pos.z = actor->fixed.z >> 16;
    } else {
        Obj_move_by_heading(actor, actor->speedX, actor->speedY, actor->speedZ);
    }
    actor->angle.y += work->turn;
    actor->scaleX += work->growX;
    actor->scaleY += work->growY;
    actor->scaleZ += work->growZ;
    if (actor->soundOn != 0) {
        switch (actor->sound) {
        case 0:
            if (actor->soundTimer == 0) {
                Sound_call(0xD6, 0, 0);
                actor->soundTimer = 0x12;
            } else {
                actor->soundTimer--;
            }
            break;
        case 1:
            if (actor->soundTimer == 0) {
                Sound_call(0xD7, 0, 0);
                actor->soundTimer = 0xA;
            } else {
                actor->soundTimer--;
            }
            break;
        case 2:
            if (actor->soundTimer == 0) {
                Sound_call(0xD7, 0, 0);
                actor->soundTimer = 8;
            } else {
                actor->soundTimer--;
            }
            break;
        case 3:
            Sound_call(0xDA, 0, 0);
            actor->soundOn = 0;
            break;
        case 4:
            Sound_call(0xD9, 0, 0);
            actor->soundOn = 0;
            break;
        }
    }
    if (work->face != work->oldFace) {
        actor->face = work->face;
    }
    if (actor->oldAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

