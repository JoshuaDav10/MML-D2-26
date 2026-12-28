#ifndef ROCK_NEO_PART_KINDS_H
#define ROCK_NEO_PART_KINDS_H

#include "types.h"

/* Smaller records: tracks, menus, list entries and parts of an object that code
 * reaches through a pointer of its own. The list is in names/fields/records.csv. */

/* Actor00_r1_leaver from byte 0x368 on */
typedef struct ACTOR00_R1_LEAVER_FROM_368 {
    u16 state_flags;                     /* 0x0: Bit 1 frees the actor and bit 2 says message 0 was shown */
    s16 frame_random;                    /* 0x2: Random number drawn each frame */
    u8 sight_probe;                      /* 0x4: Start of the sight probe record */
    u8 x5[0xC - 0x5];
    s16 target_x;                        /* 0xC: X of the place to walk to */
    s16 target_y;                        /* 0xE: Y of the place to walk to */
    s16 target_z;                        /* 0x10: Z of the place to walk to */
    u8 x12[0x14 - 0x12];
    s16 wait_timer;                      /* 0x14: Countdown run down by one each frame */
    s16 keep_timer;                      /* 0x16: Frames before the actor may be freed for distance */
} ACTOR00_R1_LEAVER_FROM_368;

/* Actor07_r7 from byte 0x348 on */
typedef struct ACTOR07_R7_FROM_348 {
    u16 speed_timer;                     /* 0x0: Frames counted between the changes of the vertical speed */
    u8 x2[0x4 - 0x2];
    s32 rise_speed;                      /* 0x4: Vertical speed in 16.16 while coming down or rising */
    s16 joint_angle;                     /* 0x8: Angle handed to the model build to turn a part */
    u16 joint_speed;                     /* 0xA: Step by which the joint angle changes each frame */
    u16 joint_timer;                     /* 0xC: Frames counted so the joint speed grows every fourth one */
} ACTOR07_R7_FROM_348;

/* Placement record used to make the turret actor */
typedef struct ACTOR0E_PLACE {
    u8 spawn_flags;                      /* 0x0: Flags byte given to the new actor */
    u8 x1[0x2 - 0x1];
    u8 kind;                             /* 0x2: Kind of the new actor */
    u8 variant;                          /* 0x3: Variant of the new actor */
    u8 x4[0x7 - 0x4];
    u8 heading_sixteenths;               /* 0x7: Heading divided by 16 */
    s32 spawn_bytes;                     /* 0x8: Word copied to bytes 0xC to 0xF of the actor */
    s16 position[3];                     /* 0xC: Start position */
} ACTOR0E_PLACE;

/* Actor24_r1 from byte 0x348 on */
/* The model joints of any actor whose own record does not list them. */
typedef struct ACTOR_JOINTS {
    u8 x0[0x180 - 0x0];
    s16 joint_pos[16][4];                /* 0x180: x y z and colour of each joint */
} ACTOR_JOINTS;

/* A small object just made from a zone list. Its own first routine may use these bytes for something else. */
typedef struct SMALL_OBJ_PLACED {
    u8 x0[0x1C - 0x0];
    s16 placed_x, placed_y, placed_z;    /* 0x1C: Position from the zone list */
} SMALL_OBJ_PLACED;

typedef struct ACTOR3E_FROM_348 {
    u8 x0[0x30 - 0x0];
    s16 fly_timer;                       /* 0x30: Countdown of the flying and chasing actions */
} ACTOR3E_FROM_348;

typedef struct ACTOR24_R1_FROM_348 {
    u16 act_flags;                       /* 0x0: Bit 0 sends it back to action 0 */
    s16 random;                          /* 0x2: New random number each frame */
    s32 sight_probe;                     /* 0x4: First word of the sight probe record */
    u8 x8[0xC - 0x8];
    s16 walk_target_x;                   /* 0xC: X of the point it walks to */
    s16 walk_target_y;                   /* 0xE: Y of the point it walks to */
    s16 walk_target_z;                   /* 0x10: Z of the point it walks to */
} ACTOR24_R1_FROM_348;

/* Actor2C from byte 0x308 on */
typedef struct ACTOR2C_FROM_308 {
    u8 *controller;                      /* 0x0: Event work that spawned the actor */
    u8 *splash_effect;                   /* 0x4: Effect started when the actor begins to rise */
    u8 x8[0x14 - 0x8];
    u16 action_flags;                    /* 0x14: Bits for done and active and attack and cooldown and drive and death */
    s16 random_value;                    /* 0x16: Random number drawn each frame */
    u16 sight_timer;                     /* 0x18: Frames the player has been in sight and used to time attacks */
    s16 gun_heading;                     /* 0x1A: Heading of the gun joint */
    u16 drive_distance;                  /* 0x1C: Distance left to drive */
    u16 top_speed;                       /* 0x1E: Top forward speed of the drive */
    u16 circle_kind;                     /* 0x20: 1 or 2 for how tightly the actor circles and 0 for no circling */
    u16 circle_timer;                    /* 0x22: Frames of circling left */
    s16 cooldown_timer;                  /* 0x24: Frames before the player is looked for again */
    u16 bob_phase;                       /* 0x26: Counter that drives the bobbing */
    u16 placed_height;                   /* 0x28: Height byte of the placement times 20 */
    u8 x2A[0x2C - 0x2A];
    s16 hit_x;                           /* 0x2C: X of the hit sphere ahead of the actor */
    s16 hit_y;                           /* 0x2E: Y of the hit sphere ahead of the actor */
    s16 hit_z;                           /* 0x30: Z of the hit sphere ahead of the actor */
    u8 x32[0x34 - 0x32];
    s32 hit_word;                        /* 0x34: Hit received this frame with the damage in the low 24 bits */
    s32 unk_38;                          /* 0x38: set to 0 at the start; nothing found that reads it */
    u8 sight_probe[16];                  /* 0x3C: Work area of the sight probe */
} ACTOR2C_FROM_308;

/* Actor32 from byte 0x328 on */
typedef struct ACTOR32_FROM_328 {
    u16 work_flags;                      /* 0x0: Work flags: 1 action done and 2 takes hits and 4 hit this frame */
    u16 random;                          /* 0x2: New random number each frame */
    s16 timer;                           /* 0x4: Frame countdown of the action */
    s16 wait_timer;                      /* 0x6: Countdown of work flag 0x10 */
    u8 x8[0xC - 0x8];
    s16 rock_step;                       /* 0xC: Position in the roll rocking table or -1 */
    u8 xE[0x10 - 0xE];
    s16 attack;                          /* 0x10: Attack value from the parameter table */
    s16 rise_speed;                      /* 0x12: Speed upward toward the target height */
    s16 sink_speed;                      /* 0x14: Speed downward toward the target height */
    u8 x16[0x20 - 0x16];
    s32 hit_word;                        /* 0x20: Hit word of the hit sphere with damage in the low 24 bits */
    u8 x24[0x28 - 0x24];
    u8 sight_probe[16];                  /* 0x28: Work area of the sight probe */
} ACTOR32_FROM_328;

/* Actor32_r2 from byte 0x308 on */
typedef struct ACTOR32_R2_FROM_308 {
    u8 x0[0x14 - 0x0];
    u16 state_flags;                     /* 0x14: Done and active and hit and turn and attack and death bits */
    s16 random;                          /* 0x16: New random number each frame */
    s16 action_timer;                    /* 0x18: Frames left in the current action */
    s16 unk_1A;                          /* 0x1A: set to 0 at the start; nothing found that reads it */
    u8 x1C[0x1E - 0x1C];
    u16 attack;                          /* 0x1E: Attack value put into the hit sphere */
    s16 rise_speed;                      /* 0x20: Speed upward toward the goal height */
    s16 sink_speed;                      /* 0x22: Speed downward toward the goal height */
    u8 x24[0x26 - 0x24];
    s16 leg_left;                        /* 0x26: Distance left before it turns back */
    s16 cruise_height;                   /* 0x28: Height it flies at inside the map box */
    s16 roll_step;                       /* 0x2A: Step in the roll table or -1 */
    s32 unk_2C;                          /* 0x2C: set to 0 at the start; nothing found that reads it */
    s32 unk_30;                          /* 0x30: set to 0 at the start; nothing found that reads it */
    s32 unk_34;                          /* 0x34: set to 0 at the start; nothing found that reads it */
    s32 hit_word;                        /* 0x38: Reply of the hit sphere with the damage in the low bits */
    s32 unk_3C;                          /* 0x3C: set to 0 at the start; nothing found that reads it */
    u8 sight_probe[16];                  /* 0x40: Work area of the sight probe */
} ACTOR32_R2_FROM_308;

/* Actor32_r3 from byte 0x308 on */
typedef struct ACTOR32_R3_FROM_308 {
    u8 *leader;                          /* 0x0: Leader of the formation */
    u16 act_flags;                       /* 0x4: Bits for action done and hittable and hit and firing and dead */
    u16 random;                          /* 0x6: New random number each frame */
    u16 attack_value;                    /* 0x8: Attack value put into the hit sphere */
    s16 fire_timer;                      /* 0xA: Counts frames while firing and a pair goes every fourth */
    s16 idle_step;                       /* 0xC: Step in the idle roll table or -1 */
    s16 step_timer;                      /* 0xE: Frame count of the current flight step */
    u8 x10[0x12 - 0x10];
    s16 sway_accel_x;                    /* 0x12: X acceleration set by the flight script */
    s16 sway_accel_y;                    /* 0x14: Y acceleration set by the flight script */
    s16 sway_accel_z;                    /* 0x16: Z acceleration set by the flight script */
    u8 x18[0x1A - 0x18];
    s16 sway_script_no;                  /* 0x1A: Which of the two sway scripts runs */
    u8 x1C[0x20 - 0x1C];
    s16 home_x;                          /* 0x20: X of the point it is put back at */
    s16 home_y;                          /* 0x22: Y of the point it is put back at */
    s16 home_z;                          /* 0x24: Z of the point it is put back at */
    u8 x26[0x28 - 0x26];
    s32 hit_word;                        /* 0x28: Hits received by the hit sphere */
    u8 x2C[0x30 - 0x2C];
    u8 sight_probe[16];                  /* 0x30: Work area of the sight probe */
} ACTOR32_R3_FROM_308;

/* Actor35 from byte 0x308 on */
typedef struct ACTOR35_FROM_308 {
    u16 state_flags;                     /* 0x0: State bits of the object or the trap */
    u8 x2[0x4 - 0x2];
    s32 attack;                          /* 0x4: Attack word of the hit sphere */
    s16 sphere_x;                        /* 0x8: X of the hit sphere */
    s16 sphere_y;                        /* 0xA: Y of the hit sphere */
    s16 sphere_z;                        /* 0xC: Z of the hit sphere */
    u8 xE[0x10 - 0xE];
    s16 sphere_offset_x;                 /* 0x10: First offset of the sphere turned by the heading */
    s16 sphere_offset_y;                 /* 0x12: Height offset of the sphere */
    s16 sphere_offset_z;                 /* 0x14: Third offset of the sphere turned by the heading */
    s16 sphere_radius;                   /* 0x16: Radius of the hit sphere */
    s32 hit_word;                        /* 0x18: Reply of the hit sphere with the damage in the low bits */
    u8 x1C[0x20 - 0x1C];
    u8 sight_probe[16];                  /* 0x20: Work area of the sight probe */
} ACTOR35_FROM_308;

/* Actor57 from byte 0x1D8 on */
typedef struct ACTOR57_FROM_1D8 {
    s16 step_timer;                      /* 0x0: Countdown of the running action */
    u8 x2[0x5 - 0x2];
    u8 die_blast_count;                  /* 0x5: Number of death blasts set off so far */
    u8 lob_direction;                    /* 0x6: Index into the table of lob headings */
    u8 x7[0x178 - 0x7];
    s32 hit_word;                        /* 0x178: Reply of the hit sphere with damage in the low 24 bits */
    u8 x17C[0x188 - 0x17C];
    u8 sight_probe;                      /* 0x188: Start of the sight probe record */
    u8 x189[0x1D0 - 0x189];
    s32 map_hit;                         /* 0x1D0: Result of the map test with 0xF00 meaning a wall */
    s16 turn_back_heading;               /* 0x1D4: Heading to turn to after a wall */
    s16 damage_sum;                      /* 0x1D6: Damage built up toward a heavy hit */
    u8 x1D8[0x1DA - 0x1D8];
    u16 random;                          /* 0x1DA: Random number drawn each frame */
    u8 state_flags;                      /* 0x1DC: Bit 4 heavy hit, 8 hit sphere and wall turn, 0x10 sees the player, 0x20 wanders */
} ACTOR57_FROM_1D8;

/* Actor5D from byte 0x348 on */
typedef struct ACTOR5D_FROM_348 {
    u8 x0[0x2 - 0x0];
    s16 anim_start;                      /* 0x2: Start step given to the animation */
    s32 face_script;                     /* 0x4: Address of the face script */
    u8 face_frame;                       /* 0x8: Present cell of the face script */
    s8 face_shown;                       /* 0x9: Cell last loaded and -1 forces a load */
    s8 face_index;                       /* 0xA: Entry in the face script */
    u8 shadow_kind;                      /* 0xB: Which shadow is drawn */
} ACTOR5D_FROM_348;

/* Actor62 from byte 0x348 on */
typedef struct ACTOR62_FROM_348 {
    u8 x0[0x2 - 0x0];
    s16 goal_heading;                    /* 0x2: Heading to turn about to */
    u8 x4[0x8 - 0x4];
    u32 player_range;                    /* 0x8: Distance to the player */
    s32 hit_word;                        /* 0xC: Hit word cleared each frame */
    u8 x10[0x14 - 0x10];
    s16 above_point[4];                  /* 0x14: Point a little above the actor kept while in play */
    u8 x1C[0x24 - 0x1C];
    s16 home_pos[4];                     /* 0x24: Start position */
} ACTOR62_FROM_348;

/* Actor63 from byte 0x348 on */
typedef struct ACTOR63_FROM_348 {
    s16 home_x;                          /* 0x0: Position at init on x */
    s16 home_y;                          /* 0x2: Position at init on y */
    s16 home_z;                          /* 0x4: Position at init on z */
    u8 x6[0xC - 0x6];
    u8 *script_set;                      /* 0xC: Four scripts picked at random by command 0x91 */
    u8 *script;                          /* 0x10: Next command byte */
    u8 script_flags;                     /* 0x14: Bit 1 is player noticed and bit 2 is no solid test */
    u8 reactions_left;                   /* 0x15: Jumps back it has left */
    u16 command_timer;                   /* 0x16: Frame count of the present command */
    s32 map_hit;                         /* 0x18: Result of the map test */
    s16 command_arg0;                    /* 0x1C: walk goal x or chase stop range */
    s16 command_arg1;                    /* 0x1E: walk goal z or chase offset on x */
    s16 chase_offset_z;                  /* 0x20: Offset from the player on z that it chases */
    u8 x22[0x40 - 0x22];
    s32 hit_word;                        /* 0x40: Hit word of its sphere */
} ACTOR63_FROM_348;

/* Actor base stepped by joint index times 8 to read a model joint */
typedef struct ACTOR_JOINT_STEP {
    u8 x0[0x180 - 0x0];
    u16 joint_x;                         /* 0x180: X of the model joint */
    u16 joint_y;                         /* 0x182: Y of the model joint */
    u16 joint_z;                         /* 0x184: Z of the model joint */
} ACTOR_JOINT_STEP;

/* Object aimed at a point */
typedef struct AIMED_OBJ {
    u8 x0[0x4A - 0x0];
    s16 move_time;                       /* 0x4A: Frames to reach the point */
} AIMED_OBJ;

/* Area change work */
typedef struct AREA_CHANGE {
    u8 x0[0x10 - 0x0];
    s16 exit_heading;                    /* 0x10: Heading that picks the leaving camera script */
} AREA_CHANGE;

/* Work of an area routine */
typedef struct AREA_ROUTINE_WORK {
    u8 x0[0x4 - 0x0];
    u8 step;                             /* 0x4: Routine step */
} AREA_ROUTINE_WORK;

/* work of an area routine */
typedef struct AREA_WORK {
    u8 x0[0x4 - 0x0];
    u8 step;                             /* 0x4: Step of the area routine */
    u8 done_mark;                        /* 0x5: Set once the routine has acted */
} AREA_WORK;

/* Table entry that sets up a background layer */
typedef struct BG_LAYER_SETUP {
    u8 layer_flags;                      /* 0x0: Value put in the layer flags byte */
    u8 x1[0x2 - 0x1];
    u16 speed_x;                         /* 0x2: Layer scroll speed in x */
    u16 speed_y;                         /* 0x4: Layer scroll speed in y */
} BG_LAYER_SETUP;

/* Big_actor09_r3 from byte 0x4E0 on */
typedef struct BIG_ACTOR09_R3_FROM_4E0 {
    u8 x0[0x4 - 0x0];
    s8 face_a_index;                     /* 0x4: Place in the first face list */
    s8 face_a_wait;                      /* 0x5: Frames left on the first face picture */
    s8 face_b_index;                     /* 0x6: Place in the second face list */
    s8 face_b_wait;                      /* 0x7: Frames left on the second face picture */
    u8 *face_a_list;                     /* 0x8: Timed picture list of the first face track */
    u8 *face_b_list;                     /* 0xC: Timed picture list of the second face track */
} BIG_ACTOR09_R3_FROM_4E0;

/* Big_actor0C from byte 0x434 on */
typedef struct BIG_ACTOR0C_FROM_434 {
    u8 volley_state;                     /* 0x0: State of the volley attack */
    u8 volley_step;                      /* 0x1: Step of the volley attack */
    u8 unk_436;                          /* 0x2: set to 0 at the start; nothing found that reads it */
    u8 volley_shots;                     /* 0x3: Shots left in the volley */
    s16 volley_timer;                    /* 0x4: Frames until the next volley shot */
    s16 volley_interval;                 /* 0x6: Frames between volley shots */
    u8 homing_state;                     /* 0x8: State of the homing shot attack */
    u8 homing_step;                      /* 0x9: Step of the homing shot attack */
    u8 xA[0xE - 0xA];
    s16 homing_timer;                    /* 0xE: Frames to wait after a homing shot */
    u8 x10[0x1C - 0x10];
    u8 *rear_part;                       /* 0x1C: Object shown as the rear part */
    u8 x20[0x28 - 0x20];
    s16 trail_timer;                     /* 0x28: Counts 0 to 15 and leaves a trail effect at 0 */
    u8 x2A[0x2C - 0x2A];
    u8 *volley_row;                      /* 0x2C: Table row with the volley shot count and interval */
} BIG_ACTOR0C_FROM_434;

/* Big_actor0C from byte 0x43C on */
typedef struct BIG_ACTOR0C_FROM_43C {
    u8 homing_state;                     /* 0x0: State of the homing shot attack */
    u8 homing_step;                      /* 0x1: Step of the homing shot attack */
    u8 x2[0x6 - 0x2];
    s16 homing_timer;                    /* 0x6: Frames to wait after a homing shot */
    u8 x8[0x14 - 0x8];
    u8 *rear_part;                       /* 0x14: Object shown as the rear part */
    u8 x18[0x20 - 0x18];
    s16 trail_timer;                     /* 0x20: Counts 0 to 15 and leaves a trail effect at 0 */
    u8 x22[0x24 - 0x22];
    u8 *volley_row;                      /* 0x24: Table row with the volley shot count and interval */
} BIG_ACTOR0C_FROM_43C;

/* State record of one gun */
typedef struct BIG_ACTOR0C_GUN {
    u8 state;                            /* 0x0: Picks the gun routine */
    u8 step;                             /* 0x1: Step of the gun routine */
    u8 shot_cooldown;                    /* 0x2: Frames before it may shoot again */
    u8 start_delay;                      /* 0x3: Frames before the sweep starts */
    s16 sweep_angle;                     /* 0x4: Angle from the rear of the body */
    s16 sweep_speed;                     /* 0x6: Added to the angle each frame */
} BIG_ACTOR0C_GUN;

/* Big_actor12 from byte 0x3C0 on */
typedef struct BIG_ACTOR12_FROM_3C0 {
    u8 x0[0xC - 0x0];
    u8 *spark_stream;                    /* 0xC: Big actor 3 object drawing spark streams */
    u8 *spark_emitter;                   /* 0x10: Actor 0x12 object drawing spark streams */
    u16 work_flags;                      /* 0x14: Flags of the fight */
    u16 random_value;                    /* 0x16: New random number each frame */
    s16 step_timer;                      /* 0x18: Frames counted in the action step */
    u8 x1A[0x1C - 0x1A];
    s16 placed_y;                        /* 0x1C: Height it is put at */
    u8 shot_attack;                      /* 0x1E: Attack value copied to each shot */
    u8 x1F[0x20 - 0x1F];
    s16 spark_points[64];                /* 0x20: Sixteen points of the spark streams */
    u16 part_life[12];                   /* 0xA0: Life of each part */
    u16 part_life_shown[12];             /* 0xB8: Second life value of each part */
    u8 part_hit_records[96];             /* 0xD0: Hit records of the parts */
    u8 part_colors[12];                  /* 0x130: One byte per part set to 0xFF */
    u8 act7_count;                       /* 0x13C: Times action 7 has run */
    u8 act8_count;                       /* 0x13D: Times action 8 has run */
    u8 act9_count;                       /* 0x13E: Times action 9 has run */
    u8 x13F[0x140 - 0x13F];
    u8 message_wanted;                   /* 0x140: Bits of the message lines asked for */
    u8 x141[0x142 - 0x141];
    s16 frame_count;                     /* 0x142: Frames counted since the fight began */
    u8 x144[0x148 - 0x144];
    u8 sight_probe;                      /* 0x148: Start of the sight probe record */
} BIG_ACTOR12_FROM_3C0;

/* Big_actor13 from byte 0x4E0 on */
typedef struct BIG_ACTOR13_FROM_4E0 {
    u8 *face_script_a;                   /* 0x0: Script of the first face track */
    u8 *face_script_b;                   /* 0x4: Script of the second face track */
    s8 face_index_a;                     /* 0x8: Position in the first face script */
    s8 face_wait_a;                      /* 0x9: Frames left on the first face picture */
    s8 face_index_b;                     /* 0xA: Position in the second face script */
    s8 face_wait_b;                      /* 0xB: Frames left on the second face picture */
} BIG_ACTOR13_FROM_4E0;

/* Part scales of a large object */
typedef struct BIG_SCALE {
    u8 flags;                            /* 0x0: Slot flags */
    u8 x1[0x540 - 0x1];
    u8 object_scale[3];                  /* 0x540: Scale of the whole object */
    u8 x543[0x544 - 0x543];
    u8 part_scales[96];                  /* 0x544: Four bytes of scale for each part */
} BIG_SCALE;

/* Map block life entry */
typedef struct BLOCK_LIFE {
    s16 life;                            /* 0x0: Life left */
    u16 model_header_ptr[2];             /* 0x2: Pointer to the model header word */
} BLOCK_LIFE;

/* Part broken off a large object */
typedef struct BROKEN_PART {
    u8 x0[0xB - 0x0];
    u8 parent_joint;                     /* 0xB: Byte taken from the joint table */
    u8 xC[0x14 - 0xC];
    s16 pos_x;                           /* 0x14: X position */
    s16 pos_y;                           /* 0x16: Y position */
    s16 pos_z;                           /* 0x18: Z position */
    u8 x1A[0x1C - 0x1A];
    s32 fixed_x;                         /* 0x1C: X in 16.16 */
    s32 fixed_y;                         /* 0x20: Y in 16.16 */
    s32 fixed_z;                         /* 0x24: Z in 16.16 */
    u8 x28[0x88 - 0x28];
    u32 model_part;                      /* 0x88: Model part that is drawn */
    u8 matrix[32];                       /* 0x8C: Matrix copied from the part */
    s16 home_x;                          /* 0xAC: Starting x */
    s16 home_y;                          /* 0xAE: Starting y */
    s16 home_z;                          /* 0xB0: Starting z */
    u8 xB2[0xB4 - 0xB2];
    s32 color;                           /* 0xB4: Draw color */
    u8 *parent;                          /* 0xB8: Object it came from */
} BROKEN_PART;

/* Effect thrown by a bursting map block */
typedef struct BURST_RING_EFFECT {
    u8 flags;                            /* 0x0: Slot flags */
    u8 x1[0x2 - 0x1];
    u8 kind;                             /* 0x2: Effect kind */
    u8 variant;                          /* 0x3: Effect variant */
    u8 x4[0x1C - 0x4];
    s16 puff_x;                          /* 0x1C: X of a puff */
    s16 puff_y;                          /* 0x1E: Y of a puff */
    s16 puff_z;                          /* 0x20: Z of a puff */
    u8 x22[0x38 - 0x22];
    s16 blast_x;                         /* 0x38: X of a blast */
    s16 blast_y;                         /* 0x3A: Y of a blast */
    s16 blast_z;                         /* 0x3C: Z of a blast */
} BURST_RING_EFFECT;

/* Game camera record */
typedef struct CAMERA_VIEW {
    u8 x0[0x7 - 0x0];
    u8 jolt;                             /* 0x7: Height jolt that wears off */
    u8 x8[0xC - 0x8];
    s32 distance;                        /* 0xC: Distance from the target */
    s32 angle;                           /* 0x10: Heading of the camera */
    s32 pitch;                           /* 0x14: Pitch of the camera */
    u8 x18[0x48 - 0x18];
    s32 target_x;                        /* 0x48: X looked at */
    s32 target_y;                        /* 0x4C: Y looked at */
    s32 target_z;                        /* 0x50: Z looked at */
} CAMERA_VIEW;

/* Memory card menu work */
typedef struct CARD_MENU {
    s16 open;                            /* 0x0: 1 while the menu runs */
    u16 save_asked;                      /* 0x2: Non zero for saving */
    s8 mode;                             /* 0x4: Menu mode */
    s8 step;                             /* 0x5: Step of the mode */
    s16 unk_6;                           /* 0x6: set to 0 at the start; nothing found that reads it */
} CARD_MENU;

/* Box of map cells */
typedef struct CELL_BOX {
    u8 cell_x;                           /* 0x0: First cell on x */
    u8 cell_z;                           /* 0x1: First cell on z */
    u8 width;                            /* 0x2: Cells across */
    u8 depth;                            /* 0x3: Cells deep */
} CELL_BOX;

/* Header of a cell model face data */
typedef struct CELL_FACES {
    u8 texture_word_count;               /* 0x0: Number of texture words */
    u8 x1[0x2 - 0x1];
    u16 start_life;                      /* 0x2: Life word the block starts with */
    u32 texture_words[3];                /* 0x4: Texture words copied for drawing */
} CELL_FACES;

/* Map cell model with models by distance */
typedef struct CELL_MODEL {
    u8 x0[0x18 - 0x0];
    u8 *near_faces;                      /* 0x18: Face data drawn when close */
    u8 *middle_faces;                    /* 0x1C: Face data at middle distance */
    u8 *far_faces;                       /* 0x20: Face data when far */
} CELL_MODEL;

/* Box of map cells with its area */
typedef struct CELL_ZONE {
    u8 cell_x;                           /* 0x0: First cell on x */
    u8 cell_z;                           /* 0x1: First cell on z */
    u8 width;                            /* 0x2: Cells across */
    u8 depth;                            /* 0x3: Cells deep */
    s8 area_no;                          /* 0x4: Area the zone is in or -1 for any */
} CELL_ZONE;

/* Three words copied into a face record */
typedef struct CORNER_WORDS {
    s32 corner_words[3];                 /* 0x0: Packed corner words */
} CORNER_WORDS;

/* One display and drawing buffer */
typedef struct DISP_BUFFER {
    u8 x0[0xA - 0x0];
    u16 screen_y;                        /* 0xA: Screen offset on y */
    u8 xC[0x2A - 0xC];
    u8 dither;                           /* 0x2A: Dither switch */
    u8 draw_on_display;                  /* 0x2B: Allows drawing on the display area */
    u8 clear_on;                         /* 0x2C: Drawing clears the area */
    u8 clear_red;                        /* 0x2D: Clear color red */
    u8 clear_green;                      /* 0x2E: Clear color green */
    u8 clear_blue;                       /* 0x2F: Clear color blue */
    u8 x30[0x70 - 0x30];
    u32 order_table[8];                  /* 0x70: Ordering table */
} DISP_BUFFER;

/* One texture animation of event work 0x0F counted from the track index */
typedef struct EVE0F_TEX_TRACK {
    u8 x0[0x14 - 0x0];
    u8 step;                             /* 0x14: Current step of the animation */
    u8 x15[0x19 - 0x15];
    u8 wait;                             /* 0x19: Frames left on the step */
} EVE0F_TEX_TRACK;

/* One texture animation of event work 0x11 counted from the track index */
typedef struct EVE11_TEX_TRACK {
    u8 x0[0xC - 0x0];
    u8 step;                             /* 0xC: Current step of the animation */
    u8 xD[0x11 - 0xD];
    u8 wait;                             /* 0x11: Frames left on the step */
} EVE11_TEX_TRACK;

/* One texture animation of event work 0x12 counted from the track index */
typedef struct EVE12_TEX_TRACK {
    u8 x0[0x14 - 0x0];
    u8 step;                             /* 0x14: Current step of the animation */
    u8 x15[0x16 - 0x15];
    u8 wait;                             /* 0x16: Frames left on the step */
} EVE12_TEX_TRACK;

/* Position of an event work */
typedef struct EVE_POS {
    u8 x0[0x14 - 0x0];
    u16 pos_x;                           /* 0x14: X position */
    u8 x16[0x18 - 0x16];
    u16 pos_z;                           /* 0x18: Z position */
} EVE_POS;

/* Scene work of the exit walk scene */
typedef struct EXIT_SCENE {
    u8 x0[0x4 - 0x0];
    u8 step;                             /* 0x4: Scene step */
    u8 substep;                          /* 0x5: Scene substep */
    u8 x6[0xA - 0x6];
    u8 walk_step;                        /* 0xA: Step of the walk the scene holds the player in */
    u8 walk_frames;                      /* 0xB: Frames of the second walk */
    s32 timer;                           /* 0xC: Scene timer */
    s32 cue_time;                        /* 0x10: Frames of the present cue */
    u8 x14[0xA4 - 0x14];
    u8 *cue;                             /* 0xA4: Cue list */
} EXIT_SCENE;

/* one entry of a texture animation list */
typedef struct FACE_ANIM_ENTRY {
    u8 cell;                             /* 0x0: picture cell of this entry */
    u8 x1[0x2 - 0x1];
    s16 hold_frames;                     /* 0x2: frames to stay or negative count to go back */
    u8 next_cell;                        /* 0x4: picture cell of the following entry */
} FACE_ANIM_ENTRY;

/* Face script tracks of a scene actor with two frame lists */
typedef struct FACE_LISTS {
    s16 frame_count;                     /* 0x0: Frames counted for face changes */
    s16 anim_start_frame;                /* 0x2: Frame the next animation is set at */
    u8 *face_a_list;                     /* 0x4: Frame list of the first track */
    u8 *face_b_list;                     /* 0x8: Frame list of the second track */
    s8 face_a_frame;                     /* 0xC: Present picture of the first track */
    s8 face_a_shown;                     /* 0xD: Picture last loaded on the first track */
    s8 face_a_index;                     /* 0xE: Place in the first list */
    s8 face_b_frame;                     /* 0xF: Present picture of the second track */
    s8 face_b_shown;                     /* 0x10: Picture last loaded on the second track */
    s8 face_b_index;                     /* 0x11: Place in the second list */
    u8 shadow_on;                        /* 0x12: Non zero draws the shadow */
} FACE_LISTS;

/* Two face frame list tracks with no leading counters */
typedef struct FACE_LISTS_BARE {
    u8 *face_a_list;                     /* 0x0: Frame list of the first track */
    u8 *face_b_list;                     /* 0x4: Frame list of the second track */
    s8 face_a_frame;                     /* 0x8: Present picture of the first track */
    s8 face_a_shown;                     /* 0x9: Picture last loaded on the first track */
    s8 face_a_index;                     /* 0xA: Place in the first list */
    s8 face_b_frame;                     /* 0xB: Present picture of the second track */
    s8 face_b_shown;                     /* 0xC: Picture last loaded on the second track */
    s8 face_b_index;                     /* 0xD: Place in the second list */
} FACE_LISTS_BARE;

/* Eye and mouth tracks over lists of 16 bit pictures */
typedef struct FACE_PAIRS {
    s16 eyes_frame;                      /* 0x0: Present eyes picture */
    s16 eyes_shown;                      /* 0x2: Previous eyes picture */
    s16 eyes_index;                      /* 0x4: Place in the eyes list */
    s16 mouth_frame;                     /* 0x6: Present mouth picture */
    s16 mouth_shown;                     /* 0x8: Previous mouth picture */
    s16 mouth_index;                     /* 0xA: Place in the mouth list */
    u8 *eyes_list;                       /* 0xC: Picture list of the eyes */
    u8 *mouth_list;                      /* 0x10: Picture list of the mouth */
} FACE_PAIRS;

/* Model face record of 16 bytes */
typedef struct FACE_RECORD {
    u8 x0[0x4 - 0x0];
    s32 corner_words[3];                 /* 0x4: Packed corner words */
} FACE_RECORD;

/* two face scripts with their entry and wait counts */
typedef struct FACE_TRACK_PAIR {
    u8 *script_a;                        /* 0x0: script of the first track */
    u8 *script_b;                        /* 0x4: script of the second track */
    s8 entry_a;                          /* 0x8: entry of the first script */
    s8 wait_a;                           /* 0x9: frames left on the first track */
    s8 entry_b;                          /* 0xA: entry of the second script */
    s8 wait_b;                           /* 0xB: frames left on the second track */
} FACE_TRACK_PAIR;

/* Game work bytes read by raw offset */
typedef struct GAME_DATA {
    u8 x0[0x1C - 0x0];
    u32 money;                           /* 0x1C: Money held */
    u8 x20[0x5B - 0x20];
    s8 difficulty;                       /* 0x5B: Difficulty setting */
    u8 x5C[0x60 - 0x5C];
    s16 deeds_meter;                     /* 0x60: Deeds meter */
} GAME_DATA;

/* model vertex or face that the hatch moves */
typedef struct HATCH_PART {
    u8 x0[0x2 - 0x0];
    u16 vertex_y;                        /* 0x2: y of a model vertex */
    u8 x4[0x5 - 0x4];
    u8 face_v_first;                     /* 0x5: v of one face corner */
    u8 x6[0x7 - 0x6];
    u8 face_v_second;                    /* 0x7: v of another face corner */
} HATCH_PART;

/* hit word rows reached backward from the second hit word */
typedef struct HIT_ROW_BACK {
    u8 x0[0x90 - 0x0];
    s32 hit_word;                        /* 0x90: hit word of this sphere */
} HIT_ROW_BACK;

/* actor seen from 0x10 bytes per sphere to reach one hit word */
typedef struct HIT_SLOT {
    u8 x0[0x10 - 0x0];
    s32 hit_word;                        /* 0x10: hit word of this sphere */
} HIT_SLOT;

/* Shot that holds a homing slot */
typedef struct HOMING_SHOT {
    u8 x0[0xBC - 0x0];
    s16 target_point[4];                 /* 0xBC: Point of the homing target */
} HOMING_SHOT;

/* object seen from 0x20 bytes per joint to reach one joint matrix */
typedef struct JOINT_MOUNT {
    u8 x0[0x208 - 0x0];
    s32 joint_matrix_rot[4];             /* 0x208: first half of the joint matrix */
    s32 joint_matrix_pos[4];             /* 0x218: second half of the joint matrix */
} JOINT_MOUNT;

/* table of joint offsets of the player */
typedef struct JOINT_OFFSET_LIST {
    u8 x0[0x20 - 0x0];
    s16 drill_tip_offset[3];             /* 0x20: Offset from the joint to the drill */
} JOINT_OFFSET_LIST;

/* Life panel of the status display */
typedef struct LIFE_PANEL {
    u8 x0[0xA - 0x0];
    u8 alert_frames;                     /* 0xA: Frames in a row with the alert mark lit */
    u8 rest_frames;                      /* 0xB: Frames in a row with the player at rest */
    u8 alert_lit;                        /* 0xC: Alert mark is lit */
    u8 shield_state;                     /* 0xD: 1 or 2 while the shield is down but not broken */
    u8 xE;
    u8 shield_broken;                    /* 0xF: Shield is broken and does not come back by itself */
    u8 x10[0x18 - 0x10];
    u16 down_frames;                     /* 0x18: Frames counted toward the shield coming back */
} LIFE_PANEL;

/* Group of model faces to light */
typedef struct LIGHT_FACE_GROUP {
    u8 x0[0x4 - 0x0];
    u32 faces_word;                      /* 0x4: Face count in the top byte and face address */
} LIGHT_FACE_GROUP;

/* Map block entry counted from its z word */
typedef struct MAP_BLOCK_Z {
    u16 pos_z;                           /* 0x0: Position of the block on z */
    u8 x2[0x4 - 0x2];
    s32 present_word;                    /* 0x4: The block list ends where this is zero */
} MAP_BLOCK_Z;

/* Point given as s16 x y z */
typedef struct MAP_POINT {
    s16 point_x;                         /* 0x0: X of the point */
    s16 point_y;                         /* 0x2: Y of the point */
    s16 point_z;                         /* 0x4: Z of the point */
} MAP_POINT;

/* Part scales of a 13 part object */
typedef struct MID_SCALE {
    u8 flags;                            /* 0x0: Slot flags */
    u8 x1[0x388 - 0x1];
    u8 object_scale[3];                  /* 0x388: Scale of the whole object */
    u8 x38B[0x38C - 0x38B];
    u8 part_scales[52];                  /* 0x38C: Four bytes of scale for each part */
} MID_SCALE;

/* Loaded model header */
typedef struct MODEL_DATA {
    u8 x0[0x18 - 0x0];
    u8 *face_lists[1];                   /* 0x18: Start of the face list pointers */
    u8 x1C[0x70 - 0x1C];
    u8 *parts;                           /* 0x70: Part entries of 0x14 bytes */
} MODEL_DATA;

/* Part list of one model detail level */
typedef struct MODEL_LEVEL {
    u8 x0[0x24 - 0x0];
    u32 vertex_table;                    /* 0x24: Vertex table of the first mesh entry */
} MODEL_LEVEL;

/* Mesh part of a model */
typedef struct MODEL_MESH {
    u8 x0[0x24 - 0x0];
    u8 *points;                          /* 0x24: Points of the mesh */
} MODEL_MESH;

/* Object with model and animation pointers */
typedef struct MODEL_OBJ {
    u8 x0[0x14 - 0x0];
    u32 sprite_model;                    /* 0x14: Model of an effect or small object */
    u8 x18[0x88 - 0x18];
    u8 *model;                           /* 0x88: Model of the object */
    u8 x8C[0x90 - 0x8C];
    u8 *anim_step_table;                 /* 0x90: Steps of each animation */
    u8 *anim_steps;                      /* 0x94: Steps of the running animation */
    u8 *anim_step;                       /* 0x98: Present step */
    u8 *joint_offsets;                   /* 0x9C: Joint offsets */
    u8 *packed_poses;                    /* 0xA0: Packed poses of each animation */
    u8 anim_frame;                       /* 0xA4: Pose of the present step */
    u8 anim_frames_left;                 /* 0xA5: Frames left of the present step */
    u8 xA6[0xAC - 0xA6];
    u8 anim_no;                          /* 0xAC: Running animation */
    u8 xAD[0xF8 - 0xAD];
    u8 joint_table[96];                  /* 0xF8: Four bytes for each part */
    u8 x158[0x240 - 0x158];
    u8 part_matrices[768];               /* 0x240: Matrix of each part of 32 bytes */
} MODEL_OBJ;

/* Model point of 8 bytes */
typedef struct MODEL_VERTEX {
    s16 vert_x;                          /* 0x0: Point x */
    s16 vert_y;                          /* 0x2: Point y */
    s16 vert_z;                          /* 0x4: Point z */
} MODEL_VERTEX;

/* Talk and path state of a townsperson counted from 0x348 */
typedef struct NPC_STATE {
    u16 talk_flags;                      /* 0x0: 2 can be examined and 4 is talking */
    u8 talk_saved_anim;                  /* 0x2: Animation saved for after the talk */
    u8 talk_step;                        /* 0x3: Step of the talk */
    u8 x4[0x8 - 0x4];
    s16 timer;                           /* 0x8: Frame countdown */
    s16 home_heading;                    /* 0xA: Heading it was placed with */
    u8 xC[0x14 - 0xC];
    s16 back;                            /* 0x14: On the way back or on the second side */
    s16 left;                            /* 0x16: Frames of the line left */
    s16 side_left;                       /* 0x18: Frames left on the side */
    s16 reversed;                        /* 0x1A: Going round the other way */
    s16 turn_target;                     /* 0x1C: Heading to turn to */
    s16 length;                          /* 0x1E: Frames of one side */
} NPC_STATE;

/* Pad record of one port */
typedef struct PAD_PORT {
    u8 status;                           /* 0x0: 0xFF when the read failed */
    u8 type_byte;                        /* 0x1: Pad type in the high nibble */
    u16 raw_buttons;                     /* 0x2: Raw buttons low when down */
    s32 raw_sticks;                      /* 0x4: Raw stick bytes */
    u8 x8[0x24 - 0x8];
    u8 pad_type;                         /* 0x24: Pad type */
    u8 flags_25;                         /* 0x25: Flags; the low two bits are tested; meaning unknown */
    u16 held;                            /* 0x26: Buttons held */
    u16 prev_held;                       /* 0x28: Buttons held the frame before */
    u16 pressed;                         /* 0x2A: Buttons newly pressed */
    u16 released;                        /* 0x2C: Buttons newly released */
    u16 double_tapped;                   /* 0x2E: Buttons double tapped */
    s32 sticks;                          /* 0x30: Stick bytes */
    u8 x34[0x36 - 0x34];
    u8 flag_36;                          /* 0x36: Set from the low bits of flags_25; meaning unknown */
    u8 x37;
    u8 tap_state[8];                     /* 0x38: Double tap state for each button */
    u8 tap_timer[8];                     /* 0x40: Double tap timer for each button */
} PAD_PORT;

/* One step of a palette animation */
typedef struct PALETTE_STEP {
    u8 colour_index_low;                 /* 0x0: Low byte of the first colour index */
    u8 colour_index_high;                /* 0x1: High byte of the first colour index */
    u8 duration;                         /* 0x2: Frames of the step */
    s8 next;                             /* 0x3: Jump to the next step */
} PALETTE_STEP;

/* actor seen from 8 bytes per part to reach one part position */
typedef struct PART_SPOT {
    u8 x0[0x180 - 0x0];
    u16 spot_x;                          /* 0x180: x of the part position */
    u16 spot_y;                          /* 0x182: y of the part position */
    u16 spot_z;                          /* 0x184: z of the part position */
} PART_SPOT;

/* Emitter block that starts at byte 0x88 of its actor */
typedef struct PARTICLE_EMITTER {
    s8 move_style;                       /* 0x0: Index of the particle motion routine */
    u8 draw_mask;                        /* 0x1: One bit for each source that is drawn */
    u8 x2[0x3 - 0x2];
    u8 source_count;                     /* 0x3: Number of particle sources */
    u8 source_level[6];                  /* 0x4: Level of each source up to 0x40 */
    u8 xA[0xB - 0xA];
    s8 draw_style;                       /* 0xB: Index of the particle drawing routine */
    s32 frame_count;                     /* 0xC: Frames the emitter has run */
} PARTICLE_EMITTER;

/* Source point of a particle */
typedef struct PARTICLE_ORIGIN {
    u16 pos_x;                           /* 0x0: X of the source point */
    u16 pos_y;                           /* 0x2: Y of the source point */
    u16 pos_z;                           /* 0x4: Z of the source point */
} PARTICLE_ORIGIN;

/* One particle of an emitter */
typedef struct PARTICLE_SPARK {
    u8 *source_point;                    /* 0x0: Point the particle starts from */
    u8 state;                            /* 0x4: 0 to start and 1 alive and 2 stopped */
    u8 age;                              /* 0x5: Frames alive */
    s16 life_left;                       /* 0x6: Frames left to live */
    u16 size;                            /* 0x8: Size of the sprite */
    u16 pos_x;                           /* 0xA: X of the particle */
    u16 pos_y;                           /* 0xC: Y of the particle */
    u16 pos_z;                           /* 0xE: Z of the particle */
} PARTICLE_SPARK;

/* Node of a driving path with its box and ways out */
typedef struct PATH_NODE {
    u8 x0[0x4 - 0x0];
    s16 pos_x;                           /* 0x4: X of the node */
    s16 pos_z;                           /* 0x6: Z of the node */
    s16 width;                           /* 0x8: Width of the box around the node */
    s16 depth;                           /* 0xA: Depth of the box around the node */
    s8 exits[4];                         /* 0xC: Node index for each way out or -1 */
} PATH_NODE;

/* Player shot hit reply */
typedef struct PL_SHOT_HIT {
    u8 x0[0xC4 - 0x0];
    u32 hit_word;                        /* 0xC4: Hit reply of the shot */
} PL_SHOT_HIT;

/* Player bytes for weapons and area entry */
typedef struct PLAYER_ARMS {
    u8 x0[0x8 - 0x0];
    s32 state_word;                      /* 0x8: Mode act and step */
    u8 xC[0xBD - 0xC];
    u8 control;                          /* 0xBD: Control bits */
    u8 xBE[0x170 - 0xBE];
    s8 weapon_right_no;                  /* 0x170: Weapon on the right arm */
    s8 weapon_left_no;                   /* 0x171: Weapon on the left arm */
    s8 chosen_weapon_no;                 /* 0x172: Special weapon chosen */
    u8 x173[0x44E - 0x173];
    s8 weapon_mode;                      /* 0x44E: Weapon mode */
    s8 weapon_on;                        /* 0x44F: Which arm weapon is on */
    u8 equipped_parts[3];                /* 0x450: Part bytes compared on leaving the sub screen */
    u8 x453[0x4F7 - 0x453];
    s8 repeat_level;                     /* 0x4F7: Repeat level of the first weapon slot */
    u8 x4F8[0x528 - 0x4F8];
    s8 weapon6_special_level;            /* 0x528: Special level of weapon 6 */
} PLAYER_ARMS;

/* Player bytes used by the camera reset */
typedef struct PLAYER_CAMERA {
    u8 x0[0x14 - 0x0];
    s16 pos_x;                           /* 0x14: X position */
    s16 pos_y;                           /* 0x16: Y position */
    s16 pos_z;                           /* 0x18: Z position */
    u8 x1A[0x56 - 0x1A];
    s16 heading;                         /* 0x56: Facing direction */
    u8 x58[0x44D - 0x58];
    s8 camera_distance_test;             /* 0x44D: Turns on the follow camera distance test */
} PLAYER_CAMERA;

/* Player bytes offset by eight times the weapon number */
typedef struct PLAYER_WEAPON_ROW {
    u8 x0[0x4F5 - 0x0];
    s8 bullet_level;                     /* 0x4F5: Bullet level */
    u8 x4F6[0x4FA - 0x4F6];
    u16 ammo;                            /* 0x4FA: Ammo left */
} PLAYER_WEAPON_ROW;

/* Three s16 coordinates */
typedef struct POINT {
    s16 pos_x;                           /* 0x0: X coordinate */
    s16 pos_y;                           /* 0x2: Y coordinate */
    s16 pos_z;                           /* 0x4: Z coordinate */
} POINT;

/* Three 16.16 coordinates */
typedef struct POINT_FIXED {
    s32 fixed_x;                         /* 0x0: X in 16.16 */
    s32 fixed_y;                         /* 0x4: Y in 16.16 */
    s32 fixed_z;                         /* 0x8: Z in 16.16 */
} POINT_FIXED;

/* object with posed model parts that a small object rides on */
typedef struct POSED_OWNER {
    u8 x0[0x180 - 0x0];
    u16 part0_x;                         /* 0x180: X of the first model part */
    u16 part0_y;                         /* 0x182: Y of the first model part */
    u16 part0_z;                         /* 0x184: Z of the first model part */
    u8 x186[0x1E8 - 0x186];
    s32 part0_matrix[8];                 /* 0x1E8: Turn of the first model part */
} POSED_OWNER;

/* Entry taken from the sprite queue */
typedef struct QUEUED_SPRITE {
    u8 x0[0x4 - 0x0];
    s32 color_code;                      /* 0x4: Colour and GPU code */
    s32 pos_xy;                          /* 0x8: Packed x and y of the point */
    u8 xC[0x10 - 0xC];
    s32 pos_z;                           /* 0x10: Z of the point */
} QUEUED_SPRITE;

/* Eight character name of a record row */
typedef struct RANK_NAME {
    u8 name_chars[8];                    /* 0x0: Characters of the name */
} RANK_NAME;

/* Saved block read back into the player */
typedef struct SAVE_DATA {
    u8 x0[0x1CE - 0x0];
    u16 life_max;                        /* 0x1CE: Maximum life */
    u8 x1D0[0x1D4 - 0x1D0];
    u8 knockdown_resist;                 /* 0x1D4: Saved knockdown resistance */
    u8 move_options;                     /* 0x1D5: Saved move options */
    u8 armor;                            /* 0x1D6: Saved armor */
    u8 x1D7[0x1D8 - 0x1D7];
    u8 weapon_right_no;                  /* 0x1D8: Saved right weapon number */
    u8 weapon_left_no;                   /* 0x1D9: Saved left weapon number */
    u8 chosen_weapon_no;                 /* 0x1DA: Saved special weapon brought along */
    u8 chosen_left_no;                   /* 0x1DB: Saved weapon the left arm gets back */
    u8 weapon12_flags;                   /* 0x1DC: Saved flags of weapon 12 */
    u8 x1DD;
    u8 weapon_mode;                      /* 0x1DE: Saved weapon mode */
    u8 weapon_on;                        /* 0x1DF: Saved weapon on byte */
    u8 x1E0[0x208 - 0x1E0];
    u8 rb_parts_equip_data[4];           /* 0x208: Saved buster parts fitted */
    u8 rb_parts_sort_data[0x20];         /* 0x20C: Saved buster parts owned and not fitted */
    u8 weapon_data[16][8];               /* 0x22C: Saved levels and ammo of each weapon */
} SAVE_DATA;

/* Scripted camera record */
typedef struct SCE_CAMERA {
    u8 x0[0x8 - 0x0];
    u8 use_eye;                          /* 0x8: Stands at the eye point */
    u8 x9[0x42 - 0x9];
    s16 heading;                         /* 0x42: Whole part of the heading */
    u8 x44[0x46 - 0x44];
    s16 pitch;                           /* 0x46: Whole part of the pitch */
    u8 x48[0x4A - 0x48];
    s16 distance;                        /* 0x4A: Whole part of the distance */
    u8 x4C[0x70 - 0x4C];
    s32 eye_x;                           /* 0x70: X of the standing point */
    s32 eye_y;                           /* 0x74: Y of the standing point */
    s32 eye_z;                           /* 0x78: Z of the standing point */
    u8 x7C[0xA0 - 0x7C];
    s32 origin_x;                        /* 0xA0: X of the origin */
    s32 origin_y;                        /* 0xA4: Y of the origin */
    s32 origin_z;                        /* 0xA8: Z of the origin */
} SCE_CAMERA;

/* Object taken by a scene */
typedef struct SCE_SPAWNED {
    u8 x0[0x2 - 0x0];
    u8 kind;                             /* 0x2: Object kind */
    u8 x3[0x6 - 0x3];
    u8 enable;                           /* 0x6: Enable bits */
    u8 x7[0x14 - 0x7];
    s32 pos_xy;                          /* 0x14: X and y position */
    u16 pos_z;                           /* 0x18: Z position */
    u8 x1A[0x1C - 0x1A];
    s32 fixed_x;                         /* 0x1C: X in 16.16 */
    s32 fixed_y;                         /* 0x20: Y in 16.16 */
    s32 fixed_z;                         /* 0x24: Z in 16.16 */
    u8 x28[0x38 - 0x28];
    s32 small_xy;                        /* 0x38: X and y of a small object */
    s32 small_z_param;                   /* 0x3C: Z and parameter of a small object */
    u8 x40[0x54 - 0x40];
    s16 pitch;                           /* 0x54: Pitch */
    u16 heading;                         /* 0x56: Facing direction */
    s16 roll;                            /* 0x58: Roll */
} SCE_SPAWNED;

/* Cue of a scene cue list */
typedef struct SCENE_CUE_ROW {
    u8 shot;                             /* 0x0: Shot number */
    u8 part;                             /* 0x1: Part number */
    s16 duration;                        /* 0x2: Frames the cue lasts */
    u8 *routine;                         /* 0x4: Routine of the cue */
    u8 next_shot;                        /* 0x8: Shot number of the next cue */
    u8 next_part;                        /* 0x9: Part number of the next cue */
} SCENE_CUE_ROW;

/* Face of a scene actor with fade timer and two face tracks */
typedef struct SCENE_FACE {
    s16 fade_timer;                      /* 0x0: Frames of the fade in */
    s16 start_frame;                     /* 0x2: Start frame of the next animation */
    u8 *frames_a;                        /* 0x4: Frame list of the first track */
    u8 *frames_b;                        /* 0x8: Frame list of the second track */
    s8 picture_a;                        /* 0xC: Picture shown on the first track */
    s8 prev_picture_a;                   /* 0xD: Picture shown last on the first track */
    s8 index_a;                          /* 0xE: Position in the first list */
    s8 picture_b;                        /* 0xF: Picture shown on the second track */
    s8 prev_picture_b;                   /* 0x10: Picture shown last on the second track */
    s8 index_b;                          /* 0x11: Position in the second list */
    s8 has_shadow;                       /* 0x12: Set when a shadow is drawn */
} SCENE_FACE;

/* Actor in scene slot 0 that the small objects hold on to */
typedef struct SCENE_LEAD_BODY {
    u8 x0[0xE - 0x0];
    s8 lift_table_row;                   /* 0xE: Picks the row of lift heights */
    u8 xF[0x98 - 0xF];
    u8 *anim_step;                       /* 0x98: Current animation step */
    u8 x9C[0x180 - 0x9C];
    s16 joint0_x;                        /* 0x180: World position of joint 0 (x) */
    s16 joint0_y;                        /* 0x182: World position of joint 0 (y) */
    s16 joint0_z;                        /* 0x184: World position of joint 0 (z) */
    u8 x186[0x198 - 0x186];
    s16 joint3_x;                        /* 0x198: World position of joint 3 (x) */
    s16 joint3_y;                        /* 0x19A: World position of joint 3 (y) */
    s16 joint3_z;                        /* 0x19C: World position of joint 3 (z) */
    u8 x19E[0x1A0 - 0x19E];
    s16 joint4_x;                        /* 0x1A0: World position of joint 4 (x) */
    s16 joint4_y;                        /* 0x1A2: World position of joint 4 (y) */
    s16 joint4_z;                        /* 0x1A4: World position of joint 4 (z) */
    u8 x1A6[0x1B8 - 0x1A6];
    s16 joint7_x;                        /* 0x1B8: World position of joint 7 (x) */
    s16 joint7_y;                        /* 0x1BA: World position of joint 7 (y) */
    s16 joint7_z;                        /* 0x1BC: World position of joint 7 (z) */
} SCENE_LEAD_BODY;

/* Slot of a scene task */
typedef struct SCENE_TASK {
    u8 x0[0x2 - 0x0];
    s8 step;                             /* 0x2: Step of the task */
    u8 x3[0x8 - 0x3];
    s16 timer;                           /* 0x8: Frames left of a wait */
} SCENE_TASK;

/* Screen fade record */
typedef struct SCREEN_FADE {
    u8 x0[0x1 - 0x0];
    s8 fade_step;                        /* 0x1: 0 fading in 1 fading out 2 waiting */
    u8 x2[0x4 - 0x2];
    u8 timer_low;                        /* 0x4: Cleared when the fade starts */
    u8 x5[0x8 - 0x5];
    s16 covered;                         /* 0x8: Screen cover is on */
    s16 direction;                       /* 0xA: 1 fading in */
    u16 speed_or_wait;                   /* 0xC: Level change per frame then frames left to wait */
    u16 level;                           /* 0xE: Brightness of the cover */
} SCREEN_FADE;

/* One entry of a timed texture script */
typedef struct SCRIPT_ENTRY {
    u8 cell;                             /* 0x0: Texture cell to show */
    u8 x1[0x2 - 0x1];
    s16 hold_frames;                     /* 0x2: Frames to hold and zero or less goes back */
} SCRIPT_ENTRY;

/* Object that casts a floor shadow */
typedef struct SHADOW_CASTER {
    u8 x0[0x14 - 0x0];
    u16 pos_x;                           /* 0x14: X position */
    s16 pos_y;                           /* 0x16: Y position */
    u16 pos_z;                           /* 0x18: Z position */
    u8 x1A[0x56 - 0x1A];
    u16 heading;                         /* 0x56: Facing direction */
    u8 x58[0x76 - 0x58];
    s8 ridden;                           /* 0x76: Shadow stays at the own height when set */
} SHADOW_CASTER;

/* Effect or small object positions */
typedef struct SHIFTED_OBJ {
    u8 flags;                            /* 0x0: Bit 2 picks which position moves */
    u8 x1[0x1C - 0x1];
    u16 effect_x;                        /* 0x1C: X moved when bit 2 is clear */
    u8 x1E[0x20 - 0x1E];
    u16 effect_z;                        /* 0x20: Z moved when bit 2 is clear */
    u8 x22[0x38 - 0x22];
    u16 small_x;                         /* 0x38: X moved when bit 2 is set */
    u8 x3A[0x3C - 0x3A];
    u16 small_z;                         /* 0x3C: Z moved when bit 2 is set */
} SHIFTED_OBJ;

/* Shot01 from byte 0x14 on */
typedef struct SHOT01_FROM_14 {
    u8 x0[0x50 - 0x0];
    s16 aim_heading;                     /* 0x50: Heading the shot is sent along */
    u8 x52[0x86 - 0x52];
    u16 spin;                            /* 0x86: Turning angle of the plain picture */
    u8 x88[0xA8 - 0x88];
    s32 hit_word;                        /* 0xA8: Reply of the hit sphere */
} SHOT01_FROM_14;

/* Shot04 from byte 0xCC on */
typedef struct SHOT04_FROM_CC {
    u8 *route_nodes;                     /* 0x0: Table of 8 byte route nodes */
    u8 *start_records;                   /* 0x4: Table of route records used before the first turn */
    u8 *loop_nodes;                      /* 0x8: Fixed list of nodes for a looping route */
    u8 turn_from_dir;                    /* 0xC: Quarter heading at the start of the arc */
    u8 turn_to_dir;                      /* 0xD: Quarter heading after the turn */
    u8 route_node;                       /* 0xE: Route node being driven to */
    u8 route_flags;                      /* 0xF: Bits for slowing and car ahead and stopping and waiting */
    s16 speed_limit;                     /* 0x10: Speed the car may drive at */
    u16 arc_angle;                       /* 0x12: Angle gone through the quarter turn */
    s16 node_gap;                        /* 0x14: Distance to the node or a nearer car ahead */
    s16 arc_center_x;                    /* 0x16: World X of the turn centre */
    s16 arc_center_z;                    /* 0x18: World Z of the turn centre */
    s16 loop_index;                      /* 0x1A: Next entry of the fixed node list */
    s16 wait_timer;                      /* 0x1C: Frames a stopped car waits */
} SHOT04_FROM_CC;

/* Shot07 from byte 0xD0 on */
typedef struct SHOT07_FROM_D0 {
    u8 done_flags;                       /* 0x0: Bit 0 ends the shot */
    u8 anim_frame;                       /* 0x1: Frame count of the picture cycle */
    s16 random;                          /* 0x2: Random number drawn each frame */
    s16 step_timer;                      /* 0x4: Frame count of the current action */
    s16 unk_D6;                          /* 0x6: set to 0 at the start; nothing found that reads it */
    s16 veer_x;                          /* 0x8: X past which variant 1 starts to turn */
    s16 end_x;                           /* 0xA: X at which variants 0 and 1 end */
    s16 attack_value;                    /* 0xC: Attack value of the hit sphere */
    u8 slow_homing;                      /* 0xE: Non zero makes variant 2 home more slowly */
} SHOT07_FROM_D0;

/* Shot0F from byte 0xCC on */
typedef struct SHOT0F_FROM_CC {
    u16 work_flags;                      /* 0x0: Bit 0 set while it can lose life */
    s16 circle_angle;                    /* 0x2: Angle on the flight circle */
    s16 bob_phase;                       /* 0x4: Index into the sine table for the bobbing */
    u8 x6[0x8 - 0x6];
    s32 health;                          /* 0x8: Life left of the flying object */
    s32 health_before;                   /* 0xC: Life left before the last hit */
    s32 hit_word;                        /* 0x10: Hit word of the hit sphere */
} SHOT0F_FROM_CC;

/* Shot12 from byte 0xCC on */
typedef struct SHOT12_FROM_CC {
    u16 bob_phase;                       /* 0x0: Place on the sine wave of the bobbing */
    u16 base_y;                          /* 0x2: Height the shot bobs around */
    s16 step_time;                       /* 0x4: Frames of the current driving step */
    s16 goal_speed_x;                    /* 0x6: X speed to reach by the end of the driving step */
    s16 goal_speed_z;                    /* 0x8: Z speed to reach by the end of the driving step */
    s16 goal_heading;                    /* 0xA: Heading to reach by the end of the driving step */
    s16 step_next;                       /* 0xC: What follows the current driving step */
    u8 xE[0x10 - 0xE];
    s32 speed_x_fixed;                   /* 0x10: X speed in 16.16 */
    s32 speed_z_fixed;                   /* 0x14: Z speed in 16.16 */
    s32 speed_x_rate;                    /* 0x18: Change of x speed per frame */
    s32 speed_z_rate;                    /* 0x1C: Change of z speed per frame */
    s32 heading_fixed;                   /* 0x20: Heading in 16.16 */
    s32 heading_rate;                    /* 0x24: Change of heading per frame */
    s32 trail;                           /* 0x28: Value returned by the trail spawn */
    u8 *step_list;                       /* 0x2C: List of driving steps for the variant */
    s16 big_sphere_pos[3];               /* 0x30: Centre of the radius 0x100 hit sphere */
    u8 x36[0x38 - 0x36];
    s16 small_sphere_pos[3];             /* 0x38: Centre of the radius 0x60 hit sphere */
} SHOT12_FROM_CC;

/* Shot28 from byte 0x88 on */
typedef struct SHOT28_FROM_88 {
    u8 x0[0x4 - 0x0];
    s16 model_matrix[9];                 /* 0x4: Rotation and scale matrix of the model */
    u8 x16[0x24 - 0x16];
    u16 draw_x;                          /* 0x24: Copy of the X position kept beside the model */
    u16 draw_y;                          /* 0x26: Copy of the Y position kept beside the model */
    u16 draw_z;                          /* 0x28: Copy of the Z position kept beside the model */
    u8 x2A[0x2C - 0x2A];
    s32 model_color;                     /* 0x2C: Colour word of the model */
    u8 x30[0x34 - 0x30];
    s32 hit_word;                        /* 0x34: First of the four hit words of the sphere */
    s32 hit_word_second;                 /* 0x38: Second of the four hit words */
    s32 hit_word_third;                  /* 0x3C: Third of the four hit words */
    s32 hit_word_fourth;                 /* 0x40: Fourth of the four hit words */
} SHOT28_FROM_88;

/* Shot30 from byte 0x3C on */
typedef struct SHOT30_FROM_3C {
    u8 x0[0x50 - 0x0];
    s32 draw_matrix[8];                  /* 0x50: Matrix the beam is drawn with */
    s16 draw_x;                          /* 0x70: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0x72: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0x74: Position the model is drawn at (z) */
    u8 x76[0x78 - 0x76];
    s32 model_color;                     /* 0x78: Colour the model is drawn in */
    u8 x7C[0x90 - 0x7C];
    s32 hit_records[16];                 /* 0x90: Two words for each hit capsule */
} SHOT30_FROM_3C;

/* Shot32 from byte 0x88 on */
typedef struct SHOT32_FROM_88 {
    u8 x0[0x4 - 0x0];
    s32 draw_matrix[8];                  /* 0x4: Matrix the model is drawn with */
    s16 draw_x;                          /* 0x24: X position used for drawing */
    s16 draw_y;                          /* 0x26: Y position used for drawing */
    s16 draw_z;                          /* 0x28: Z position used for drawing */
    u8 x2A[0x2C - 0x2A];
    s32 color_word;                      /* 0x2C: Colour and primitive code word */
    u8 x30[0x3C - 0x30];
    s32 hit_word;                        /* 0x3C: Reply of the hit sphere */
} SHOT32_FROM_88;

/* Shot34 from byte 0xBC on */
typedef struct SHOT34_FROM_BC {
    s16 work_flags;                      /* 0x0: Bits for following the owner part and returning to action 0 */
    u8 x2[0x4 - 0x2];
    s16 action_timer;                    /* 0x4: Frame countdown of the running action */
    u8 x6[0x14 - 0x6];
    s32 hit_word;                        /* 0x14: Hit received by the piece */
    u8 x18[0x34 - 0x18];
    u8 *owner;                           /* 0x34: Object that carries the piece */
    s32 draw_scale_x;                    /* 0x38: Scale of the piece along x */
    s32 draw_scale_y;                    /* 0x3C: Scale of the piece along y */
    s32 draw_scale_z;                    /* 0x40: Scale of the piece along z */
    u8 x44[0x48 - 0x44];
    s16 drop_height;                     /* 0x48: Height left to fall before the piece lands */
} SHOT34_FROM_BC;

/* Small_obj00_watcher from byte 0x14 on */
typedef struct SMALL_OBJ00_WATCHER_FROM_14 {
    u8 *zone_list;                       /* 0x0: Zone list of this stage and area */
    u8 *current_zone;                    /* 0x4: Zone record the player is in */
    s8 current_zone_id;                  /* 0x8: Id of that zone or -1 for none */
} SMALL_OBJ00_WATCHER_FROM_14;

/* Small_obj05 from byte 0x2C on */
typedef struct SMALL_OBJ05_FROM_2C {
    u16 work_flags;                      /* 0x0: Work flags of the container */
    u16 random_bits;                     /* 0x2: Random number whose low bit picks the drop row */
    s32 hit_word;                        /* 0x4: Hit word with damage in the low 24 bits */
    s32 matrix_z;                        /* 0x8: Byte 0x34 of the object, set to 0 at the start */
    u8 xC[0x18 - 0xC];
    s16 box_life;                        /* 0x18: Life of the container */
    s16 story_flag;                      /* 0x1A: Story flag set when the container breaks */
} SMALL_OBJ05_FROM_2C;

/* Object tested against solid objects */
typedef struct SOLID_MOVER {
    u8 x0[0x7C - 0x0];
    s16 solid_result;                    /* 0x7C: Result of the last solid test */
} SOLID_MOVER;

/* Sound request seen by the voice check */
typedef struct SOUND_PLACED_REQUEST {
    u8 placement;                        /* 0x0: 1 for a placed sound */
    u8 x1[0x4 - 0x1];
    s16 source_x;                        /* 0x4: X of the source */
    u8 x6[0x8 - 0x6];
    s16 source_z;                        /* 0x8: Z of the source */
} SOUND_PLACED_REQUEST;

/* Sound command request */
typedef struct SOUND_REQUEST {
    u8 x0[0x2 - 0x0];
    s16 sound_code;                      /* 0x2: Sound number */
    s32 replay_arg;                      /* 0x4: Zero keeps the same song playing */
} SOUND_REQUEST;

/* Sound volumes and fades */
typedef struct SOUND_STATE {
    u8 x0[0x8 - 0x0];
    s16 effect_volume;                   /* 0x8: Sound effect volume */
    u8 xA[0x10 - 0xA];
    s16 effect_fade;                     /* 0x10: Fade of the effect volume */
    s16 music_fade;                      /* 0x12: Fade of the music volume */
} SOUND_STATE;

/* one spark of a stream */
typedef struct SPARK_PARTICLE {
    u8 *origin;                          /* 0x0: point the spark starts from */
    u8 state;                            /* 0x4: 0 new and 1 moving and 2 stopped */
    u8 age;                              /* 0x5: count that darkens the spark */
    u16 life;                            /* 0x6: frames left */
    u16 size;                            /* 0x8: size of the sprite */
    u16 pos_x;                           /* 0xA: x of the spark */
    s16 pos_y;                           /* 0xC: y of the spark */
    s16 pos_z;                           /* 0xE: z of the spark */
} SPARK_PARTICLE;

/* block of nine spark streams */
typedef struct SPARK_STREAMS {
    s8 move_no;                          /* 0x0: which spark movement is used */
    u8 x1[0xC - 0x1];
    u16 shown_mask;                      /* 0xC: one bit per stream that is drawn */
    s8 draw_no;                          /* 0xE: which spark drawing is used */
    u8 xF[0x12 - 0xF];
    u16 frame_count;                     /* 0x12: frames since the streams started */
    s32 color;                           /* 0x14: colour passed to the drawing */
} SPARK_STREAMS;

/* Position and heading a scene actor starts at */
typedef struct SPAWN_PLACE {
    s16 pos_x;                           /* 0x0: X position */
    s16 pos_y;                           /* 0x2: Y position */
    u16 pos_z;                           /* 0x4: Z position */
    u16 heading;                         /* 0x6: Facing direction */
} SPAWN_PLACE;

/* Record that fills a spawned actor */
typedef struct SPAWN_RECORD {
    u8 x0[0x1 - 0x0];
    u8 actor_kind;                       /* 0x1: Kind of actor */
    u8 routine;                          /* 0x2: Routine number */
    u8 x3[0x4 - 0x3];
    u8 variant;                          /* 0x4: Variant */
    u8 x5[0x8 - 0x5];
    s32 spawn_param;                     /* 0x8: Word copied to offset 0xC */
    s16 pos_x;                           /* 0xC: X position */
    s16 pos_y;                           /* 0xE: Y position */
    u16 pos_z;                           /* 0x10: Z position */
    u16 heading;                         /* 0x12: Facing direction */
} SPAWN_RECORD;

/* Queued sprite quad from Sprite_queue_alloc */
typedef struct SPRITE_PACKET {
    u8 x0[0x4 - 0x0];
    s32 color_code;                      /* 0x4: Colour and primitive code word */
    s32 position_xy;                     /* 0x8: X and y of the sprite */
    s32 uv0_clut;                        /* 0xC: First texture corner and palette */
    s32 position_z;                      /* 0x10: Z of the sprite */
    s32 uv1_page;                        /* 0x14: Second texture corner and page */
    s32 size;                            /* 0x18: Half width of the sprite */
    s32 uv2;                             /* 0x1C: Third texture corner */
    s32 draw_flags;                      /* 0x20: Flags read by the queue drawing */
    s32 uv3;                             /* 0x24: Fourth texture corner */
} SPRITE_PACKET;

/* Start of a task slot */
typedef struct TASK_SLOT_HEAD {
    u16 state;                           /* 0x0: Task state */
    u8 x2[0x8 - 0x2];
    s32 thread;                          /* 0x8: Thread handle given to CloseTh */
} TASK_SLOT_HEAD;

/* Kernel thread control block */
typedef struct THREAD_BLOCK {
    u8 x0[0x78 - 0x0];
    u32 saved_gp;                        /* 0x78: Saved gp register */
    u8 x7C[0x94 - 0x7C];
    u32 saved_status;                    /* 0x94: Saved status register */
} THREAD_BLOCK;

/* GPU tile primitive */
typedef struct TILE_PRIM {
    u8 x0[0x3 - 0x0];
    u8 word_count;                       /* 0x3: Length of the packet */
    u8 red;                              /* 0x4: Red */
    u8 green;                            /* 0x5: Green */
    u8 blue;                             /* 0x6: Blue */
    u8 prim_code;                        /* 0x7: Primitive code */
    s16 screen_x;                        /* 0x8: Left */
    s16 screen_y;                        /* 0xA: Top */
    s16 width;                           /* 0xC: Width */
    s16 height;                          /* 0xE: Height */
} TILE_PRIM;

/* Motion script state of a title screen actor */
typedef struct TITLE_MOTION {
    u8 *script;                          /* 0x0: Motion script */
    u16 script_pos;                      /* 0x4: Position in the script */
    s16 wait_frames;                     /* 0x6: Frames left of the script wait */
    s16 turn_rate;                       /* 0x8: Added to the heading each frame */
    s16 grow_x;                          /* 0xA: Added to the x scale each frame */
    s16 grow_y;                          /* 0xC: Added to the y scale each frame */
    s16 grow_z;                          /* 0xE: Added to the z scale each frame */
    u8 x10[0x12 - 0x10];
    u8 move_direct;                      /* 0x12: Speed moves the position without the heading */
    u8 face_no;                          /* 0x13: Face the script asks for */
} TITLE_MOTION;

/* Work area of the title screen task */
typedef struct TITLE_WORK {
    u8 state;                            /* 0x0: Title state */
    u8 step;                             /* 0x1: Step within the state */
    u8 x2[0x4 - 0x2];
    s16 wait_frames;                     /* 0x4: Frames left on the picture */
    s16 show_timer;                      /* 0x6: Frames left of the actor show */
    u16 show_set;                        /* 0x8: Actor script set of the show */
    u16 show_step;                       /* 0xA: Step of the actor show */
    s8 menu_cursor;                      /* 0xC: Menu entry under the cursor */
    u8 xD;
    s16 unk_E;                           /* 0xE: set to 1 on the way back to the title; nothing found that reads it */
} TITLE_WORK;

/* Trigger spot record of 0x10 bytes */
typedef struct TRIGGER_SPOT {
    s8 routine_no;                       /* 0x0: Picks the spot routine and -1 ends the list */
    s8 message_no;                       /* 0x1: Message the spot shows */
    s8 left;                             /* 0x2: Left edge in map squares */
    s8 top;                              /* 0x3: Top edge in map squares */
    u16 width;                           /* 0x4: Width in map squares */
    u16 depth;                           /* 0x6: Depth in map squares */
    s8 step;                             /* 0x8: Step of the spot routine */
    u8 x9[0xC - 0x9];
    s16 wait_frames;                     /* 0xC: Frames counted or left to wait */
} TRIGGER_SPOT;

/* Object that looks from its aim point */
typedef struct VIEWER_OBJ {
    u8 x0[0x56 - 0x0];
    s16 heading;                         /* 0x56: Facing direction */
    u8 x58[0xC4 - 0x58];
    u16 aim_x;                           /* 0xC4: X looked from */
    u16 aim_y;                           /* 0xC6: Y looked from */
    u16 aim_z;                           /* 0xC8: Z looked from */
} VIEWER_OBJ;

/* Weapon12 from byte 0x88 on */
typedef struct WEAPON12_FROM_88 {
    u8 x0[0x4 - 0x0];
    s32 draw_matrix[8];                  /* 0x4: Matrix the shield is drawn with */
    s16 draw_x;                          /* 0x24: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0x26: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0x28: Position the model is drawn at (z) */
    u8 x2A[0x2C - 0x2A];
    u32 draw_color;                      /* 0x2C: Colour word the shield is drawn with */
    u8 x30[0x34 - 0x30];
    s32 guard_hit_word;                  /* 0x34: Hit word of the sphere in group 0x4000 */
    s32 guard_hit_word_second;           /* 0x38: Second word of the guard hit reply */
    s32 hit_word;                        /* 0x3C: Hit word of the sphere in group 0 */
    s32 hit_word_second;                 /* 0x40: Second word of the hit reply */
} WEAPON12_FROM_88;

/* Weapon8 from byte 0x88 on */
typedef struct WEAPON8_FROM_88 {
    u8 x0[0x24 - 0x0];
    s16 draw_x;                          /* 0x24: X position the model is drawn at */
    s16 draw_y;                          /* 0x26: Y position the model is drawn at */
    s16 draw_z;                          /* 0x28: Z position the model is drawn at */
    u8 x2A[0x2C - 0x2A];
    s32 model_color;                     /* 0x2C: Colour word of the model */
    u8 x30[0x34 - 0x30];
    s16 target_x;                        /* 0x34: X of the homing aim point */
    s16 target_y;                        /* 0x36: Y of the homing aim point */
    s16 target_z;                        /* 0x38: Z of the homing aim point */
    u8 x3A[0x3C - 0x3A];
    s32 hit_word;                        /* 0x3C: Reply of the hit capsule */
    s32 hit_word_second;                 /* 0x40: Second word of the hit reply */
    u8 x44[0x4C - 0x44];
    s16 trail_1[4];                      /* 0x4C: Position one frame back */
    s16 trail_2[4];                      /* 0x54: Position two frames back */
    s16 trail_3[4];                      /* 0x5C: Position three frames back */
    s16 trail_4[4];                      /* 0x64: Position four frames back */
} WEAPON8_FROM_88;

/* weapon gauge panel on screen */
typedef struct WEAPON_GAUGE_PANEL {
    u8 x0[0xF - 0x0];
    u8 refill_timer;                     /* 0xF: Frames counted toward the next ammo refill */
} WEAPON_GAUGE_PANEL;

/* One row of a weapon level table */
typedef struct WEAPON_LEVEL {
    u8 x0[0x2 - 0x0];
    s16 ammo_max;                        /* 0x2: Most ammo */
    s16 range;                           /* 0x4: Range value */
    s16 repeat_value;                    /* 0x6: Repeat value */
} WEAPON_LEVEL;

#endif
