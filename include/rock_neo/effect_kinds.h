#ifndef ROCK_NEO_EFFECT_KINDS_H
#define ROCK_NEO_EFFECT_KINDS_H

#include "types.h"

/* One record for each kind of effect, where its own bytes are known. The shared
 * fields are those of obj_work.h; numbered bytes are not understood, or mean
 * more than one thing. The same list is in names/fields/kinds.csv. */

typedef struct EFFECT00_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 spawn_count;                      /* 0xB: Counts frames until the emitter makes the next piece */
    u8 xC;                               /* 0xC */
    s8 brightness;                       /* 0xD: Grey level of a piece that counts down */
    s8 piece_size;                       /* 0xE: Starting size given to each piece */
    s8 size_growth;                      /* 0xF: Added to the size of a piece each frame */
    u8 x10[0x14 - 0x10];
    s32 sprite_texture, sprite_color;    /* 0x14 */
    s16 x, y, z;                         /* 0x1C */
    u8 sprite_u, sprite_v;               /* 0x22 */
    s16 sprite_size;                     /* 0x24 */
    u16 pending_runs;                    /* 0x26: Times the next piece is run at once */
    s32 rise_speed;                      /* 0x28: Added to the y of each piece every frame */
    u8 *emitter;                         /* 0x2C: Emitter that made the piece */
} EFFECT00_WORK;

typedef struct EFFECT02_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 frame_count;                      /* 0xB: Life left on a particle or frame counter on an emitter */
    u8 xC;                               /* 0xC */
    s8 is_particle;                      /* 0xD: 0 for an emitter and not 0 for a particle */
    s8 color_no;                         /* 0xE: Index into the colour table */
    u8 xF;                               /* 0xF */
    u8 x10[0x14 - 0x10];
    s32 sprite_texture, sprite_color;    /* 0x14 */
    s16 x, y, z;                         /* 0x1C */
    u8 sprite_u, sprite_v;               /* 0x22 */
    s16 sprite_size;                     /* 0x24 */
    u8 x26[0x28 - 0x26];
    s32 size_speed;                      /* 0x28: Growth of the fine size each frame */
    s32 size_fixed;                      /* 0x2C: Sprite size with 8 fraction bits */
} EFFECT02_WORK;

typedef struct EFFECT05_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 frame_count;                      /* 0xB: Frames counted up by the emitter and down by a particle */
    u8 particle_kind;                    /* 0xC: Effect kind given to the spawned particles */
    s8 is_particle;                      /* 0xD: Zero for an emitter and set for a particle */
    s8 color_type;                       /* 0xE: Picks the texture and the colour step */
    u8 xF;                               /* 0xF */
    u8 x10[0x14 - 0x10];
    s32 sprite_texture, sprite_color;    /* 0x14 */
    s16 x, y, z;                         /* 0x1C */
    u8 sprite_u, sprite_v;               /* 0x22 */
    s16 sprite_size;                     /* 0x24 */
} EFFECT05_WORK;

typedef struct EFFECT06_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 is_piece;                         /* 0xD: Set on a spawned piece and clear on the emitter */
    u8 xE;                               /* 0xE */
    s8 flash_frame;                      /* 0xF: Frame index into the flash colour table */
    u8 x10[0x14 - 0x10];
    s32 sprite_word;                     /* 0x14: Word that picks the sprite picture */
    s32 sprite_color;                    /* 0x18: Colour word of the sprite */
    u8 x1C[0x22 - 0x1C];
    u8 tex_u;                            /* 0x22: Texture u corner of the sprite */
    u8 tex_v;                            /* 0x23: Texture v corner of the sprite */
    s16 size;                            /* 0x24: Size of the sprite */
    u16 anim_frame;                      /* 0x26: Frame of the four picture cycle */
    u8 *owner;                           /* 0x28: Object or effect this one is placed from */
} EFFECT06_WORK;

typedef struct EFFECT07_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    u8 x10[0x14 - 0x10];
    s32 sprite_word;                     /* 0x14: Word that picks the sprite picture */
    s32 sprite_color;                    /* 0x18: Colour word of the sprite */
    u8 x1C[0x22 - 0x1C];
    u8 tex_u;                            /* 0x22: Texture u corner of the sprite */
    u8 tex_v;                            /* 0x23: Texture v corner of the sprite */
    s16 size;                            /* 0x24: Size of the sprite */
    u16 fade_level;                      /* 0x26: Grey level in 8.8 that falls each frame */
    u8 *owner;                           /* 0x28: Object the sprite follows */
    s32 offset_x;                        /* 0x2C: Offset from the owner along x */
    s32 offset_y;                        /* 0x30: Offset from the owner along y */
    s32 offset_z;                        /* 0x34: Offset from the owner along z */
} EFFECT07_WORK;

typedef struct EFFECT0B_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 is_particle;                      /* 0xD: 0 for an emitter and 1 for a particle */
    s8 life_left;                        /* 0xE: Frames of life left in a particle or given by the emitter */
    u8 xF;                               /* 0xF */
    u8 x10[0x14 - 0x10];
    s32 sprite_texture, sprite_color;    /* 0x14 */
    s16 x, y, z;                         /* 0x1C */
    u8 sprite_u, sprite_v;               /* 0x22 */
    s16 sprite_size;                     /* 0x24 */
} EFFECT0B_WORK;

typedef struct EFFECT0D_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    u8 x10[0x14 - 0x10];
    s32 sprite_texture, sprite_color;    /* 0x14 */
    s16 x, y, z;                         /* 0x1C */
    u8 sprite_u, sprite_v;               /* 0x22 */
    s16 sprite_size;                     /* 0x24 */
    s16 spin_angle;                      /* 0x26: Angle the sprite is turned to */
    u8 *owner;                           /* 0x28: Emitter that made the sprite */
    s32 pos_fixed_x;                     /* 0x2C: X position with 16 fraction bits before the sway */
    s32 pos_fixed_y;                     /* 0x30: Y position with 16 fraction bits */
    s32 pos_fixed_z;                     /* 0x34: Z position with 16 fraction bits */
    s32 size_fixed;                      /* 0x38: Sprite width with 16 fraction bits */
    s16 spin_fixed;                      /* 0x3C: Sprite turn with 8 fraction bits */
    s16 sway_angle;                      /* 0x3E: Phase of the sway in x */
} EFFECT0D_WORK;

typedef struct EFFECT0F_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 life_timer;                       /* 0xB: Frames left before the effect is freed */
    u8 xC, xD, xE, xF;                   /* 0xC */
    u8 x10[0x24 - 0x10];
    s16 size;                            /* 0x24: Sprite size */
    s16 color_step;                      /* 0x26: Amount taken off the colour each frame while shrinking */
} EFFECT0F_WORK;

typedef struct EFFECT10_STATE {
    u16 width_speed;                     /* 0x2C: Speed at which the model widens */
    u16 width_accel;                     /* 0x2E: Change of the widening speed each frame */
    u16 width;                           /* 0x30: Width built up from the widening speed */
    u16 height_speed;                    /* 0x32: Speed at which the height changes */
    u16 height_accel;                    /* 0x34: Change of the height speed each frame */
    u16 height;                          /* 0x36: Height built up from the height speed */
    u8 x38[0x40 - 0x38];
    s32 model_color;                     /* 0x40: Colour word of the model */
} EFFECT10_STATE;

typedef struct EFFECT10_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 fade_level;                       /* 0xB: Count that fades the colour in variant 1 */
    s8 table_row;                        /* 0xC: Row of the growth speed tables */
    u8 xD, xE, xF;                       /* 0xD */
    u8 x10[0x18 - 0x10];
    s16 scale_x;                         /* 0x18: X scale of the model matrix */
    u8 x1A[0x20 - 0x1A];
    s16 scale_y;                         /* 0x20: Y scale of the model matrix */
    u8 x22[0x28 - 0x22];
    s16 scale_z;                         /* 0x28: Z scale of the model matrix */
    u8 x2A[0x2C - 0x2A];
    EFFECT10_STATE state;                /* 0x2C */
} EFFECT10_WORK;

typedef struct EFFECT11_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    u8 x10[0x18 - 0x10];
    s32 sprite_color;                    /* 0x18: Colour and code word of the sprite */
    u16 pos_x;                           /* 0x1C: X position of the piece */
    u16 pos_y;                           /* 0x1E: Y position of the piece */
    u16 pos_z;                           /* 0x20: Z position of the piece */
    u8 x22[0x28 - 0x22];
    s16 speed_x;                         /* 0x28: X speed added each frame */
    u16 speed_y;                         /* 0x2A: Y speed which gravity is added to */
    s16 speed_z;                         /* 0x2C: Z speed added each frame */
    u16 gravity;                         /* 0x2E: Added to the Y speed each frame */
    s16 fade_timer;                      /* 0x30: Frames of the fade */
    u8 x32[0x34 - 0x32];
    s32 sprite_uv_first;                 /* 0x34: First texture word of the sprite */
    s32 sprite_uv_second;                /* 0x38: Second texture word of the sprite */
    u32 sprite_uv_rest;                  /* 0x3C: Last two texture coordinate pairs packed in one word */
} EFFECT11_WORK;

typedef struct EFFECT13_STATE {
    s32 base_heading;                    /* 0x28: Heading it flies along before the weave */
    u16 bob_angle;                       /* 0x2C: Angle of the up and down bob */
    s16 life_timer;                      /* 0x2E: Frames left to live */
    s32 hit_word;                        /* 0x30: Reply of the hit sphere */
    u8 x34[0x38 - 0x34];
    u16 origin_x;                        /* 0x38: X where it started */
    u16 origin_y;                        /* 0x3A: Height it bobs around */
    u16 origin_z;                        /* 0x3C: Z where it started */
    u8 x3E[0x40 - 0x3E];
    u8 shade;                            /* 0x40: Grey level of the sprite */
    u8 picture_no;                       /* 0x41: Which sprite picture is shown */
    u16 weave_count;                     /* 0x42: Counter that drives the sideways weave */
} EFFECT13_STATE;

typedef struct EFFECT13_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 owner_id;                         /* 0xC: Id of the object that counts the live pieces */
    s8 weave_seed;                       /* 0xD: Starting value of the weave count */
    u8 xE, xF;                           /* 0xE */
    u8 x10[0x14 - 0x10];
    s32 sprite_texture, sprite_color;    /* 0x14 */
    s16 x, y, z;                         /* 0x1C */
    u8 sprite_u, sprite_v;               /* 0x22 */
    s16 sprite_size;                     /* 0x24 */
    u8 x26[0x28 - 0x26];
    EFFECT13_STATE state;                /* 0x28 */
} EFFECT13_WORK;

typedef struct EFFECT15_STATE {
    u8 sprite_slots[32];                 /* 0x28: Sixteen pairs of flags and frame for the sprites */
} EFFECT15_STATE;

typedef struct EFFECT15_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 owner_id;                         /* 0xC: Object id of the object the trail follows */
    s8 size_row;                         /* 0xD: Picks the distance and lift and size of the trail */
    u8 xE;                               /* 0xE */
    s8 age;                              /* 0xF: Frames lived up to 64 which gates the start of each sprite */
    u8 x10[0x28 - 0x10];
    EFFECT15_STATE state;                /* 0x28 */
} EFFECT15_WORK;

typedef struct EFFECT17_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 brightness;                       /* 0xB: Level that dims the variants above 0 */
    u8 side_bits;                        /* 0xC: Bits that pick the start speed and the turning side */
    u8 xD, xE, xF;                       /* 0xD */
    u8 x10[0x2C - 0x10];
    s16 grow_speed;                      /* 0x2C: Growth of the size each frame */
    u8 x2E[0x30 - 0x2E];
    s16 size;                            /* 0x30: Size used to scale the model */
    s16 length_speed;                    /* 0x32: Growth of the length each frame */
    u16 length_accel;                    /* 0x34: Change of the length growth each frame */
    s16 length;                          /* 0x36: Length used to scale the model */
    u8 x38[0x40 - 0x38];
    u32 color;                           /* 0x40: Colour word of the model */
} EFFECT17_WORK;

typedef struct EFFECT18_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 owner_id;                         /* 0xC: Id of the object the lines close in on */
    u8 xD, xE, xF;                       /* 0xD */
    u8 x10[0x28 - 0x10];
    u8 lines[32];                        /* 0x28: Four line records of 8 bytes each */
} EFFECT18_WORK;

typedef struct EFFECT19_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 frame_timer;                      /* 0xB: Frames left on the current picture */
    s8 play_sound;                       /* 0xC: Non-zero plays a sound at the start */
    s8 base_y;                           /* 0xD: Low byte of the first y */
    u8 xE, xF;                           /* 0xE */
    u8 x10[0x14 - 0x10];
    s32 sprite_texture;                  /* 0x14: Texture word of the sprite */
    s32 sprite_color;                    /* 0x18: Colour word of the sprite */
    u8 x1C[0x22 - 0x1C];
    u8 sprite_u;                         /* 0x22: Texture corner of the current picture across */
    u8 sprite_v;                         /* 0x23: Texture corner of the current picture down */
    s16 sprite_size;                     /* 0x24: Size of the current picture */
    u8 x26[0x38 - 0x26];
    s16 spawn_pos[3];                    /* 0x38: Position the effect was asked for */
} EFFECT19_WORK;

typedef struct EFFECT1A_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 spawn_no;                         /* 0xB: Number the sprite was spawned with */
    s8 owner_id;                         /* 0xC: Id of the object the effect is placed on */
    u8 xD;                               /* 0xD */
    s8 timer;                            /* 0xE: Frame countdown of the picture change or fade */
    u8 xF;                               /* 0xF */
    u8 x10[0x14 - 0x10];
    s32 sprite_word;                     /* 0x14: Word that picks the sprite picture */
    s32 sprite_color;                    /* 0x18: Colour word of the sprite */
    u8 x1C[0x22 - 0x1C];
    u8 tex_u;                            /* 0x22: Texture u corner of the sprite */
    u8 tex_v;                            /* 0x23: Texture v corner of the sprite */
    s16 size;                            /* 0x24: Size of the sprite */
} EFFECT1A_WORK;

typedef struct EFFECT1C_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 brightness;                       /* 0xB: Brightness used to make the sprite colour */
    s8 owner_id;                         /* 0xC: Id of the object the sprite follows */
    s8 spawn_index;                      /* 0xD: Picks the offset and timing of this sprite */
    u8 xE;                               /* 0xE */
    s8 anim_frame;                       /* 0xF: Current sprite frame */
    u8 x10[0x26 - 0x10];
    u16 draw_offset;                     /* 0x26: Probably a draw order offset */
    s16 fall_timer;                      /* 0x28: Delay frames and then the frame of the fall */
} EFFECT1C_WORK;

typedef struct EFFECT88_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 sound_on;                         /* 0xC: Set when the explosion sound is to play */
    u8 xD, xE, xF;                       /* 0xD */
    u8 x10[0x14 - 0x10];
    s32 sprite_texture;                  /* 0x14: Texture word of the sprite variant */
    u8 x18[0x38 - 0x18];
    s16 pos_x;                           /* 0x38: Position on x */
    s16 pos_y;                           /* 0x3A: Position on y */
    s16 pos_z;                           /* 0x3C: Position on z */
    s16 size;                            /* 0x3E: Size of the explosion with half of it used for the hit sphere */
    s32 color;                           /* 0x40: Colour word */
    s16 grow_speed;                      /* 0x44: Growth speed of the size */
    s16 grow_accel;                      /* 0x46: Change of the growth speed */
} EFFECT88_WORK;

#endif
