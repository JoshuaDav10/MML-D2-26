#include "common.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"

extern u16 *Sound_area_song_tbl[]; /* per stage: one sound code for each area, 0xFFFF for none */
/* 1-byte alias of Game_work: Game_work is large, so with -G8 its address is
   "expensive" and cc1 CSEs &Game_work+0x50 into a callee-saved register.
   The alias makes the address cheap, so cc1 emits independent bare refs and
   GAS -G0 expands them to the target's lui/%lo(Game_work+0x50) form.
   Game_work has no %gp_rel( hit in the extracted asm, so gprel.py drops the
   resulting `.extern Game_work,1` (no COMMON leak) and does not gp-rewrite. */
extern u8 Game_work_b __asm__("Game_work");

#define GWB(off, type) (*(type *)((u8 *)&Game_work_b + (off)))

void Sound_call(s32 code, s32 arg1, s32 arg2);

void Sound_seq_stop_all(void);

extern u8 Sound_slot_playing[];

extern u8 Sound_code_tbl[];

void Sound_mix_step(void);

typedef struct {
    s16 left;
    s16 right;
} SpuVolume;

typedef struct {
    u32 voice;
    u32 mask;
    SpuVolume volume;
    SpuVolume volmode;
    SpuVolume volumex;
    u16 pitch;
    u16 note;
    u16 sample_note;
    s16 envx;
    u32 addr;
    u32 loop_addr;
    s32 a_mode;
    s32 s_mode;
    s32 r_mode;
    u16 ar;
    u16 dr;
    u16 sr;
    u16 rr;
    u16 sl;
    u16 adsr1;
    u16 adsr2;
} SpuVoiceAttr; /* 0x40 — PSYQ libspu voice attributes */

typedef struct {
    u8 prior, mode, vol, pan;
    u8 center, shift, min, max;
    u8 vibW, vibT, porW, porT;
    u8 pbmin, pbmax, reserved1, reserved2;
    u16 adsr1;
    u16 adsr2;
    s16 prog;
    s16 vag;
    s16 reserved[4];
} VagAtr; /* 0x20 — PSYQ libsnd tone attribute (matches caller's 0x20 stride) */

typedef struct {
    u8 type_bank;     /* top 2 bits: which player in Sound_play_tbl; low 6: sound bank */
    u8 program;       /* effect: VAB program; music: sequence file, and loop choice */
    u8 tone_priority; /* high nibble: tone or sequence slot; low: priority */
    u8 layers_voice;  /* bits 5-6: extra tones; bits 0-4: SPU voice or SEP track */
} SND_VOICE; /* 0x4 — entry of Sound_code_tbl, one for each sound code */

extern u8 Sound_voice_priority[];

void Sound_volume_pan(void *, u16, s16 *, s16 *, s16);

s32 Sound_note_pitch_fine(s32, s32);

s32 SsUtGetVagAddr(s16, s16);

void SpuSetKeyOnWithAttr(SpuVoiceAttr *);

extern u16 *Sound_area_song_tbl[];

extern u8 Area_change_stage_no;

extern u8 Area_change_area_no;

void Sound_fade_request(u8);

extern u8 Sound_fade_speed;   /* how far a fade moves in one frame */
void SsSeqStop(s16);
void SsSepStop(s16, u8);

s32 SsUtKeyOffV();
void SpuSetKey(s32, u32);

extern s32 Sound_reverb_tbl[];
extern s32 *Sound_reverb_now[];
extern s16 Sound_song_st0a_area0;
extern s16 Sound_song_st13_area11;
extern s16 Sound_song_st1b_area6;
s32 Sce_flag_test(s32);
extern void (*Unk_stage_func_tbl[])(s32);
extern s32 Sound_flags; // lui-accessed (not sdata)
extern s8 Game_work[]; // this TU only reads byte x53; full type in game.h

extern s16 Sound_song_st04_area5;
extern s16 Sound_song_st05_area0;
extern s16 Sound_song_st0c_area0;

/* Stage 0x04's entry in Unk_stage_func_tbl: sets the song of its areas 0-5 to 7
 * or 2 by story flags 6 and 0x2C. */
void Sound_song_st04_fixup(void) {
    s32 a;
    s32 i;
    s16 *p;

    a = (Sce_flag_test(6) == 0 || Sce_flag_test(0x2C) != 0) ? 7 : 2;
    i = 5;
    p = &Sound_song_st04_area5;
    do {
        *p-- = a;
    } while (--i >= 0);
}

/* Stage 0x05's song fixup: sets area 0's song to 0x39 or 7 by story flags 0x204,
 * 0x206, 0x212 and 0x213. */
void Sound_song_st05_fixup(void) {
    s32 v;
    if (Sce_flag_test(0x204) != 0) {
        if (Sce_flag_test(0x206) == 0) {
            v = 0x39;
            goto done;
        }
    }
    if (Sce_flag_test(0x212) == 0) {
        v = 0x7;
        goto done;
    }
    v = Sce_flag_test(0x213);
    if (v != 0) v = 0x7;
    else v = 0x39;
done:
    Sound_song_st05_area0 = v;
}

/* Stage 0x0A's song fixup: area 0 gets 0x29 when Game_work byte 0x53 is 1, else
 * 0x108. What that byte records is unknown. */
void Sound_song_st0a_fixup(void) {
    if (Game_work[0x53] == 1) {
        Sound_song_st0a_area0 = 0x29;
    } else {
        Sound_song_st0a_area0 = 0x108;
    }
}

/* Stage 0x0C's song fixup: area 0 gets 0x16 while Game_work byte 0x53 is 1-3 and
 * story flag 0x30 is clear, else 0x108. */
void Sound_song_st0c_fixup(void) {
    s8 v = Game_work[0x53];
    s16 out;
    switch (v) {
    case 1:
    case 2:
    case 3:
        if (Sce_flag_test(0x30) == 0) {
            out = 0x16;
            break;
        }
        /* fallthrough */
    default:
        out = 0x108;
        break;
    }
    Sound_song_st0c_area0 = out;
}

extern s16 Sound_song_st10_area5;

/* Stage 0x10's song fixup: areas 0-5 get 0x17 when Game_work byte 0x53 is 1,
 * else 0x108. */
void Sound_song_st10_fixup(void) {
    s16 *p;
    s32 i;
    s16 v = (Game_work[0x53] == 1) ? 0x17 : 0x108;
    i = 5;
    p = &Sound_song_st10_area5;
    for (; i >= 0; i--) {
        *p-- = v;
    }
}

extern s16 Sound_song_st11_area4;

/* Stage 0x11's song fixup: areas 0-4 get 0x17 when Game_work byte 0x53 is 1,
 * else 0x108. */
void Sound_song_st11_fixup(void) {
    s16 *p;
    s32 i;
    s16 v = (Game_work[0x53] == 1) ? 0x17 : 0x108;
    i = 4;
    p = &Sound_song_st11_area4;
    for (; i >= 0; i--) {
        *p-- = v;
    }
}

/* Stage 0x13's song fixup: area 11 gets 0x25 once story flag 0x1E1 is set, else
 * 0x30. */
void Sound_song_st13_fixup(void) {
    if (Sce_flag_test(0x1E1)) {
        Sound_song_st13_area11 = 0x25;
    } else {
        Sound_song_st13_area11 = 0x30;
    }
}

extern u16 Sound_song_st1a_area1;
extern u16 Sound_song_st1a_area2;

/* Stage 0x1A's song fixup: areas 1 and 2 get 0x2D when story flag 0x35 is set,
 * else no song. */
void Sound_song_st1a_fixup(void) {
    s32 v = Sce_flag_test(0x35);
    if (v != 0) v = 0x2D;
    else v = 0xFFFF;
    Sound_song_st1a_area1 = v;
    Sound_song_st1a_area2 = v;
}

/* Stage 0x1B's song fixup: area 6 gets 0x25 once story flag 0x1E1 is set, else
 * 0x30. */
void Sound_song_st1b_fixup(void) {
    if (Sce_flag_test(0x1E1)) {
        Sound_song_st1b_area6 = 0x25;
    } else {
        Sound_song_st1b_area6 = 0x30;
    }
}

extern u16 Sound_song_st1d_tbl[];

/* Stage 0x1D's song fixup, for one area: the current one, or with `incoming` the
 * one being entered. Its song is 0x3A, 0x3B or 0x3C by area number modulo 3, or
 * none once that area's story flag (0x616, 0x617, 0x68) is set. */
void Sound_song_st1d_fixup(s32 incoming) {
    s8 area;

    if (incoming == 0) {
        area = GWB(0x51, u8);
    } else {
        area = Area_change_area_no;
    }
    switch ((s8)(area % 3)) {
    case 0:
        Sound_song_st1d_tbl[area] = Sce_flag_test(0x616) ? 0xFFFF : 0x3A;
        break;
    case 1:
        Sound_song_st1d_tbl[area] = Sce_flag_test(0x617) ? 0xFFFF : 0x3B;
        break;
    case 2:
        Sound_song_st1d_tbl[area] = Sce_flag_test(0x68) ? 0xFFFF : 0x3C;
        break;
    }
}

/* Run before an area change. Lets the coming stage fix up its songs, then, unless
 * the coming area (Area_change_stage_no/F) has the same song as the current one, fades the
 * music out and sets bit 0x800 of Sound_flags. */
void Sound_area_music_leave(void) {
    void (*fixup)(s32);
    u16 *songs;
    u16 next;
    s32 changed;

    fixup = Unk_stage_func_tbl[Area_change_stage_no];
    if (fixup != 0) {
        fixup(1);
    }

    changed = 0;
    songs = Sound_area_song_tbl[Area_change_stage_no];
    if (songs == 0) {
        changed = 1;
    } else {
        next = songs[Area_change_area_no];
        if (next == 0xFFFF) {
            changed = 1;
        } else {
            songs = Sound_area_song_tbl[Game_work[0x50]];
            if (songs[Game_work[0x51]] != next) changed = 1;
        }
    }
    if (changed != 0) {
        Sound_fade_request(0x10);
        Sound_flags |= 0x800;
    }
}

/* Starts the current area's music: fixes up the stage's songs, then queues the
 * area's song code, or stops all sequences when it has none. */
void Sound_area_music_start(void) {
    void (*fixup)(s32);
    u16 *songs;
    u16 code;
    s32 hasSong;

    fixup = Unk_stage_func_tbl[GWB(0x50, s8)];
    if (fixup != 0) {
        fixup(0);
    }

    songs = Sound_area_song_tbl[GWB(0x50, s8)];
    code = 0;
    hasSong = 0;
    if (songs != 0) {
        code = songs[GWB(0x51, s8)];
        hasSong = code != 0xFFFF;
    }
    if (hasSong) {
        Sound_call(code, 0, 0);
    } else {
        Sound_seq_stop_all();
    }
    Sound_flags &= ~0x800;
}

/* Sets up sound at start-up: the sound library and SPU, default volumes, 15
 * voices for music, and an empty command queue, bank table and sequence tables
 * (only 4 of the 5 sequence file entries are cleared). */
void Sound_init(void) {
    typedef struct {
        u32 mask;
        u32 queueing;
    } SpuEnv_80019DE0;
    void SsInit(void);
    void SsSetTableSize(u8 *, s32, s32);
    void SsSetTickMode(s32);
    void SsSetSerialAttr(s32, s32, s32);
    void SsSetSerialVol(s32, s32, s32);
    void SpuSetEnv(SpuEnv_80019DE0 *);
    void SsStart(void);
    extern u8 Sound_seq_table[];
    extern u8 Sound_queue[];
    extern u8 *Sound_queue_end;
    extern u8 Sound_fade_bits;
    extern s16 Sound_master_volume, Sound_cd_volume, Sound_effect_volume, Sound_seq_volume;
    extern s16 Sound_master_fade, Sound_cd_fade, Sound_effect_fade, Sound_seq_fade;
    extern u8 Sound_reserved_voices, Sound_reserved_voices_set, Sound_reverb_step;
    extern s32 Sound_reverb_applied;
    extern s8 Sound_slot_kind[];
    extern u8 Sound_seq_files[];
    extern u8 Player_work[];
    extern u8 *p_Player_work;
    SpuEnv_80019DE0 env;
    s32 i;
    s32 offset;

    SsInit();
    SsSetTableSize(Sound_seq_table, 4, 4);
    SsSetTickMode(1);
    Sound_queue_end = Sound_queue;
    Sound_fade_bits = 0;
    Sound_flags = 0;
    Sound_master_volume = 0x7F;
    Sound_cd_volume = 0x7F;
    Sound_effect_volume = 0x40;
    Sound_seq_volume = 0x64;
    Sound_fade_speed = 4;
    Sound_seq_fade = 0x7F;
    Sound_effect_fade = 0x7F;
    Sound_cd_fade = 0x7F;
    Sound_master_fade = 0x7F;
    Sound_reserved_voices = 0xF;
    Sound_reserved_voices_set = 0;
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    Sound_reverb_step = 0;
    Sound_reverb_applied = 0;
    Sound_reverb_now[0] = Sound_reverb_tbl;
    for (i = 0; i < 5; i++) {
        offset = i * 8;
        *(s16 *)&Game_work[0x1B8 + offset] = -1;
        ((u8 *)Game_work)[0x1BA + offset] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        offset = i * 8;
        Sound_slot_kind[offset] = -1;
        Sound_seq_files[offset] = 0xFF;
    }
    p_Player_work = Player_work;
    env.mask = 1;
    env.queueing = 0;
    SpuSetEnv(&env);
    SsStart();
    Sound_flags |= 1;
}

/* Picks one of the two reverb settings (type, return volume, depth): 0 is no
 * reverb, 1 is type 2. Sce_stage_load passes the stage's entry of Sound_stage_reverb_tbl,
 * which is always 0 or 1. Sound_mix_step applies it. */
void Sound_reverb_set(s32 index) {
    Sound_reverb_now[0] = &Sound_reverb_tbl[index];
}

/* Sets bit 0x800 of Sound_flags and runs the current stage's song fixup. */
void Sound_song_fixup_run(void) {
    void (*fixup)(s32) = Unk_stage_func_tbl[Game_work[0x50]];
    Sound_flags |= 0x800;
    if (fixup != 0) {
        fixup(0);
    }
}

typedef struct {
    s8 type;  // 0: arg1/arg2 are pan and distance, 1: a position
    s8 x1;
    s16 code; // sound code
    s32 arg1; // pan, or x (low half)
    s32 arg2; // attenuation, or z (low half)
    s32 xC;
    s32 x10;
} SND_CMD; // 0x14 — sound command queue entry

extern SND_CMD Sound_queue[];
extern void (*Sound_play_tbl[])(SND_CMD *);

extern SND_CMD *Sound_queue_end;
extern SND_CMD Prim_queue; // queue-full sentinel slot

/* Queues a sound code with a pan (-128 to 128) and an attenuation (0 to 128) for
 * this frame's Sound_run. Dropped when the queue is full. */
void Sound_call(s32 code, s32 pan, s32 away) {
    SND_CMD *q;

    if (Sound_queue_end != &Prim_queue) {
        Sound_queue_end->type = 0;
        q = Sound_queue_end;
        q->code = code;
        q->arg1 = pan;
        q->arg2 = away;
        Sound_queue_end = q + 1;
    }
}

/* Queues a sound code at a place in the world: `pos` is read as the two words of
 * a short position (x and z are the low halves). Dropped when the queue is full. */
void Sound_call2(s32 code, s32 *pos) {
    SND_CMD *q;

    if (Sound_queue_end != &Prim_queue) {
        Sound_queue_end->type = 1;
        q = Sound_queue_end;
        q->code = code;
        q->arg1 = pos[0];
        q->arg2 = pos[1];
        /* q++ (not q + 1) — the in-place increment's anti-dependence stops
           cc1's scheduler hoisting the queue-pointer store above q->arg2 */
        q++;
        Sound_queue_end = q;
    }
}

extern s16 Sound_seq_slots[]; // 4 StageSeqSlot records; AFA, AFC, AFD are their kind, sepIndex, keep
extern s8 Sound_slot_kind[];
extern u8 Sound_slot_track[];
s16 SsIsEos(s16, s16);

/* Whether the sequence in music `slot` (0-3) is playing; 0 for an empty slot. */
s32 Sound_seq_playing_check(s32 slot) {
    s32 playing = 0;

    if (Sound_slot_kind[slot << 3] != -1) {
        s16 seq = Sound_seq_slots[slot << 2];
        if (seq != -1) {
            playing = SsIsEos(seq, Sound_slot_track[slot << 3]);
        }
    }
    return playing;
}

/* Sound, once a frame: applies volumes and reverb, notes which music slots are
 * playing, then hands each queued command to the player for its code's type.
 * Does nothing before Sound_init. Type 3 has no player in the table. */
// Two IVs (i and off) keep the Sound_slot_playing store in the symbol-indexed
// lui/$at + addu + sb form (COMPILER_IDIOMS s4: one IV would pointer-march).
void Sound_run(void) {
    SND_CMD *q;
    s32 i, off;

    if (Sound_flags != 0) {
        Sound_mix_step();
        for (i = 0, off = 0; i < 4; i++, off += 8) {
            Sound_slot_playing[off] = Sound_seq_playing_check(i);
        }
        q = Sound_queue;
        if (Sound_queue_end != q) {
            do {
                Sound_play_tbl[Sound_code_tbl[q->code * 4] >> 6](q);
                q++;
            } while (q != Sound_queue_end);
        }
        Sound_queue_end = Sound_queue;
    }
}

/* Finds which of the 5 loaded sound banks (Game_work+0x1B8, 8 bytes each) has
 * number `bank`; returns its slot or -1. */
// the separate `off` variable (not i*8) keeps the per-iteration lui/$at
// symbol-indexed lbu form
s32 Sound_bank_find(s32 bank) {
    s32 i, off;
    i = 0;
    for (off = 0; i < 5; i++, off += 8) {
        if (((u8*)Game_work)[0x1BA + off] == bank) return i;
    }
    return -1;
}

extern u8 Sound_seq_files[];

/* Finds which of the 5 loaded sequence files (Sound_seq_files) has number `id`;
 * returns its slot or -1. */
s32 Sound_seq_file_find(s32 id) {
    s32 i, off;
    i = 0;
    for (off = 0; i < 5; i++, off += 8) {
        if (Sound_seq_files[off] == id) return i;
    }
    return -1;
}

/* Works out a sound's left and right volume: from a given pan and attenuation, or
 * from its place relative to the player's heading, fading out over `distance` up
 * to 0x1388. Mono makes both sides the louder one; effect volume and fade apply,
 * except for a placed sound at distance 0, which returns at full volume. */
void Sound_volume_pan(void *request, u16 volume, s16 *outLeft, s16 *outRight, s16 distance) {
    typedef struct {
        u8 kind;  /* 0: pan and distance are given, 1: a position in the world */
        u8 x1[3];
        s32 pan;  /* 0x4, or the source's x */
        s32 away; /* 0x8, or the source's z */
    } Source_8001A274;
    s32 Vec_heading_coords(s16, s16, s16, s16);
    s32 ccos(s32);
    extern u8 *p_Player_work;
    extern u8 Sound_work[];
#define source ((Source_8001A274 *)request)
#define left ((u16 *)outLeft)
#define right ((u16 *)outRight)
    u16 level = volume * 0x81;
    s32 angle;
    s32 gain;

    switch (source->kind) {
    case 0:
        if (source->pan > 0) {
            *left = level * (0x80 - (u16)source->pan) / 128;
            *right = level;
        } else {
            *left = level;
            *right = level * (u16)(source->pan + 0x80) / 128;
        }
        if (Game_work[0x58] != 0 /* mono */) {
            if (*left > *right) {
                *right = *left;
            } else {
                *left = *right;
            }
        }
        *left = *left * (0x80 - source->away) / 128;
        *right = *right * (0x80 - source->away) / 128;
        break;
    case 1:
        if (distance == 0) {
            *right = level;
            *left = level;
            return;
        }
        angle = (((PLAYER_WORK *)p_Player_work)->heading
                 - Vec_heading_coords(((PLAYER_WORK *)p_Player_work)->x, ((PLAYER_WORK *)p_Player_work)->z,
                                 source->pan, source->away));
        angle &= 0xFFF;
        gain = (ccos(angle) << 7) >> 12;
        if (gain < 0) {
            gain = -gain;
        }
        if (angle < 0x800) {
            *left = level;
            *right = level * gain / 128;
        } else {
            *left = level * gain / 128;
            *right = level;
        }
        if (Game_work[0x58] != 0 /* mono */) {
            if (*left > *right) {
                *right = *left;
            } else {
                *left = *right;
            }
        }
        *left = *left * (0x1388 - distance) / 0x1388;
        *right = *right * (0x1388 - distance) / 0x1388;
        break;
    }
    *left = *left * *(s16 *)&((SOUND_STATE *)Sound_work)->effect_volume / 127;
    *right = *right * *(s16 *)&((SOUND_STATE *)Sound_work)->effect_volume / 127;
    *left = *left * *(s16 *)&((SOUND_STATE *)Sound_work)->effect_fade / 127;
    *right = *right * *(s16 *)&((SOUND_STATE *)Sound_work)->effect_fade / 127;
#undef source
#undef left
#undef right
}

extern s32 Sound_pitch_up_tbl[];
extern s32 Sound_pitch_down_tbl[];

/* SPU pitch for a note `semitones` away from the sample's own: 0x1000 times
 * 2^(semitones/12), from the two 16.16 tables of one octave up and down. */
s32 Sound_note_pitch(s32 semitones) {
    s32 pitch = 0x1000;
    s32 ratio;
    if (semitones >= 0) {
        ratio = Sound_pitch_up_tbl[semitones % 12];
        pitch <<= semitones / 12;
    } else {
        semitones = -semitones;
        ratio = Sound_pitch_down_tbl[semitones % 12];
        pitch >>= semitones / 12;
    }
    pitch = pitch * ratio;
    return pitch >> 16;
}

/* The same pitch with a fraction of a semitone (in 128ths), interpolated between
 * the two neighbouring notes. The empty do/while is there for the match. */
s32 Sound_note_pitch_fine(s32 semitones, s32 fraction) {
    s32 base = Sound_note_pitch(semitones);

    do {
    } while (0);
    return base + (Sound_note_pitch(semitones + 1) - base) * fraction / 128;
}

/* Keys on the entry's SPU voice with one VAB tone: volume from Sound_volume_pan,
 * pitch of the tone's lowest note, its sample and envelope. Records the priority. */
void Sound_voice_on(s32 vabId, SND_VOICE *entry, VagAtr *tone, void *request) {
    SpuVoiceAttr attr;
    s32 voice;

    voice = entry->layers_voice & 0x1F;
    Sound_volume_pan(request, tone->vol, &attr.volume.left, &attr.volume.right,
                  ((s16 *)&Game_work[0x1E0])[voice]);
    attr.voice = 1 << voice;
    attr.mask = 0x60093;
    attr.addr = SsUtGetVagAddr(vabId, tone->vag);
    attr.pitch = Sound_note_pitch_fine(tone->min - tone->center, tone->shift);
    attr.adsr1 = tone->adsr1;
    attr.adsr2 = tone->adsr2;
    Sound_voice_priority[voice] = entry->tone_priority & 0xF;
    SpuSetKeyOnWithAttr(&attr);
}

s32 SpuGetKeyStatus(u32);
s32 SquareRoot0(s32);
extern u8 *p_Player_work;

/* Whether an effect may take its voice: not from a higher priority one still keyed
 * on. A placed sound is also refused from 0x1388 away, or beyond 3000 when the
 * busy voice has equal priority; if accepted, its distance is kept for the voice. */
s32 Sound_voice_check(u8 *entry, SOUND_PLACED_REQUEST *request) {
    s32 voice = entry[3] & 0x1F;
    s32 status = SpuGetKeyStatus(1 << voice);

    if (status == 1 && (entry[2] & 0xF) < Sound_voice_priority[voice]) {
        return 0;
    }
    if (request->placement == 1) {
        s32 dx = ((PLAYER_WORK *)p_Player_work)->x - request->source_x;
        s32 dz;
        s32 distance;

        dx *= dx;
        dz = ((PLAYER_WORK *)p_Player_work)->z - request->source_z;
        dz *= dz;
        distance = SquareRoot0(dx + dz);

        if (distance >= 0x1388 ||
            (status == 1 && Sound_voice_priority[voice] >= (entry[2] & 0xF) && distance >= 0xBB9)) {
            return 0;
        }
        ((s16 *)(Game_work + 0x1E0))[voice] = distance;
    }
    return 1;
}

/* Command type 2, a sound effect: keys on the entry's tone and its extra layers,
 * if its bank is loaded. Every layer is keyed on the entry's one voice; the local
 * `voice` only stops the loop at 24. */
void Sound_effect_play(SOUND_REQUEST *request) {
    SND_VOICE *entry = &((SND_VOICE *)Sound_code_tbl)[request->sound_code];
    s32 vab = Sound_bank_find(entry->type_bank & 0x3F);

    if (vab != -1) {
        u16 voice = entry->layers_voice & 0x1F;
        VagAtr *tone = &((VagAtr (*)[0xC1])(MEM_SOUND_VAB + 0x820))[vab][(entry->tone_priority >> 4) + (entry->program & 0x7F) * 16];
        s32 layers = (entry->layers_voice & 0x60) >> 5;
        u16 vabId = *(u16 *)(Game_work + 0x1B8 + vab * 8);

        for (; layers >= 0; tone++, layers--, voice++) {
            if (voice >= 0x18) {
                break;
            }
            if (Sound_voice_check((u8 *)entry, request)) {
                Sound_voice_on(vabId, entry, tone, request);
            }
        }
    }
}

#include "stage_seq_slot.h"

void SsSeqClose(s16);
void SsSepClose(s16);
s16 SsSeqOpen(s32, s16);
void SsSeqPlay(s16, s32, s32);
extern s32 Sound_seq_data_tbl[];
extern u8 Sound_work[];

/* Command type 0, music from a SEQ file: opens it in the entry's music slot and
 * plays it, looping unless the entry's program byte is 0. Ignored if a higher
 * priority holds the slot, or if this song is already playing and arg1 is 0. */
void Sound_seq_play(SOUND_REQUEST *request) {
    SND_VOICE *entry = &((SND_VOICE *)Sound_code_tbl)[request->sound_code];
    s32 vab = Sound_bank_find(entry->type_bank & 0x3F);
    s32 seq;
    StageSeqSlot *slot;
    u8 layer;

    if (vab == -1) {
        return;
    }
    seq = Sound_seq_file_find(entry->program & 0x7F);
    if (seq == -1) {
        return;
    }
    slot = &((StageSeqSlot *)Sound_seq_slots)[entry->tone_priority >> 4];
    if (request->replay_arg == 0 && slot->keep != 0 && slot->code == request->sound_code) {
        return;
    }
    if ((entry->tone_priority & 0xF) < slot->priority) {
        return;
    }
    if (slot->handle != -1 && slot->kind != -1) {
        if (slot->kind == 0) {
            SsSeqStop(slot->handle);
            SsSeqClose(slot->handle);
        } else {
            SsSepStop(slot->handle, slot->sepIndex);
            SsSepClose(slot->handle);
        }
    }
    slot->handle = SsSeqOpen(Sound_seq_data_tbl[seq * 2], *(s16 *)(Game_work + 0x1B8 + vab * 8));
    layer = entry->tone_priority;
    slot->kind = 0;
    slot->priority = layer & 0xF;
    if (slot->handle != -1) {
        SOUND_STATE *state = Sound_work;

        if (entry->program != 0) {
            SsSeqPlay(slot->handle, 1, 0);
        } else {
            SsSeqPlay(slot->handle, 1, 1);
        }
        state->music_fade = 0x7F;
        slot->code = (u16)request->sound_code;
    }
}

s16 SsSepOpen(s32, s16, s32);
void SsSepPlay(s16, s32, s32, s32);
extern u8 Sound_sep_track_count_tbl[];
extern s16 Sound_seq_fade;

/* Command type 1, music from one track of a SEP file: as Sound_seq_play, looping
 * when bit 7 of the program byte is set. A repeat of the playing song only puts
 * the music fade back to full. */
void Sound_sep_play(SOUND_REQUEST *request) {
    SND_VOICE *entry = &((SND_VOICE *)Sound_code_tbl)[request->sound_code];
    SOUND_STATE *state = Sound_work;
    s32 vab = Sound_bank_find(entry->type_bank & 0x3F);
    s32 seq;
    StageSeqSlot *slot;

    if (vab == -1) {
        return;
    }
    seq = Sound_seq_file_find(entry->program & 0x7F);
    if (seq == -1) {
        return;
    }
    slot = &((StageSeqSlot *)Sound_seq_slots)[entry->tone_priority >> 4];
    if (request->replay_arg == 0 && slot->keep != 0 && slot->code == request->sound_code) {
        Sound_seq_fade = 0x7F;
        return;
    }
    if ((entry->tone_priority & 0xF) < slot->priority) {
        return;
    }
    if (slot->handle != -1 && slot->kind != -1) {
        if (slot->kind == 0) {
            SsSeqStop(slot->handle);
            SsSeqClose(slot->handle);
        } else {
            SsSepStop(slot->handle, slot->sepIndex);
            SsSepClose(slot->handle);
        }
    }
    slot->handle = SsSepOpen(Sound_seq_data_tbl[seq * 2], *(s16 *)(Game_work + 0x1B8 + vab * 8), Sound_sep_track_count_tbl[seq * 8]);
    {
        u8 layer = entry->tone_priority;

        slot->kind = 1;
        slot->priority = layer & 0xF;
    }
    if (slot->handle != -1) {
        slot->sepIndex = entry->layers_voice & 0x1F;
        if (entry->program & 0x80) {
            SsSepPlay(slot->handle, slot->sepIndex, 1, 0);
        } else {
            SsSepPlay(slot->handle, slot->sepIndex, 1, 1);
        }
        state->music_fade = 0x7F;
        slot->code = (u16)request->sound_code;
    }
}

/* Moves a fade level one step down (bit 0 of `fade`) or else up (bit 1), within
 * 0 to 0x7F. Returns 1 while still short of the end, 0 when done or not asked. */
s32 Sound_fade_step(s32 fade, s16 *level) {
    s32 fading = 0;

    if (fade & 3) {
        fading = 1;
        if (fade & 1) {
            *level -= Sound_fade_speed;
            if (*level <= 0) {
                *level = 0;
                fading = 0;
            }
        } else {
            *level += Sound_fade_speed;
            if (*level >= 0x7F) {
                *level = 0x7F;
                fading = 0;
            }
        }
    }
    return fading;
}

/* Once a frame: steps the four fades and sends master, CD, music, mono and reverb
 * settings to the sound library. A finished CD fade-out also queues disc
 * request Cd_xa_control(0, 1, 0). */
void Sound_mix_step(void) {
    typedef struct {
        s16 pad0;
        u16 flags;            /* 0x02, bit 15: leave the CD volume alone */
        s16 masterVolume;     /* 0x04 */
        s16 cdVolume;         /* 0x06 */
        s16 effectVolume;     /* 0x08 */
        s16 seqVolume;        /* 0x0A */
        s16 masterFade;       /* 0x0C */
        s16 cdFade;           /* 0x0E */
        s16 effectFade;       /* 0x10 */
        s16 seqFade;          /* 0x12 */
        u8 cdMix[4];          /* 0x14 */
        s8 reservedVoices;    /* 0x18 */
        s8 reservedVoicesSet; /* 0x19 */
        u8 reverbStep;        /* 0x1A */
        u8 reverbTimer;       /* 0x1B */
        u8 *reverb;           /* 0x1C, type, return volume, depth */
        u8 *reverbSet;        /* 0x20 */
    } SoundState_8001AEF0;
    extern u8 Sound_fade_bits;
    void Cd_xa_control(s32, s32, s32);
    void SsSetMVol(s16, s16);
    void SsSetSerialVol(s16, s16, s16);
    void CdMix(u8 *);
    void SsSetMono(void);
    void SsSetStereo(void);
    void SsSeqSetVol(s16, s16, s16);
    void SsSepSetVol(s16, s16, s16, s16);
    void func_80070974(s32, s8);
    void SsSetReservedVoice(u8);
    void SsUtSetReverbType(s16);
    void SsUtReverbOn(void);
    void SsUtSetReverbDepth(s16, s16);
    void SsSetRVol(s16, s16);
    SoundState_8001AEF0 *state = (SoundState_8001AEF0 *)Sound_work;
    s32 i;
    s16 *handle;
    StageSeqSlot *slot;
    u8 *reverb;
    s16 volume;
    s32 bits;             /* scratch: the CD fade bits, later the mask that ends the busy flag */

    if (Sound_fade_step(Sound_fade_bits & 3, &state->masterFade) == 0) {
        Sound_fade_bits &= 0xFC;
    }
    if (Sound_fade_step((Sound_fade_bits & 0xC) >> 2, &state->effectFade) == 0) {
        Sound_fade_bits &= 0xF3;
    }
    if (Sound_fade_step((Sound_fade_bits & 0x30) >> 4, &state->seqFade) == 0) {
        Sound_fade_bits &= 0xCF;
    }
    bits = Sound_fade_bits & 0xC0;
    Sound_flags |= 0x400;
    if (Sound_fade_step(bits >> 6, &state->cdFade) == 0) {
        if (Sound_fade_bits & 0x40) {
            Cd_xa_control(0, 1, 0);
        }
        Sound_fade_bits &= 0x3F;
    }
    volume = state->masterVolume * state->masterFade / 127;
    SsSetMVol(volume, volume);
    if (!(state->flags & 0x8000)) {
        volume = state->cdVolume * state->cdFade / 127;
        SsSetSerialVol(0, volume, volume);
        if (Game_work[0x58] != 0) {
            state->cdMix[0] = 0x7F;
            state->cdMix[1] = 0x7F;
            state->cdMix[2] = 0x7F;
            state->cdMix[3] = 0x7F;
        } else {
            state->cdMix[0] = 0x7F;
            state->cdMix[1] = 0;
            state->cdMix[2] = 0x7F;
            state->cdMix[3] = 0;
        }
        CdMix(state->cdMix);
    }
    if (Game_work[0x58] != 0) {
        SsSetMono();
    } else {
        SsSetStereo();
    }
    handle = Sound_seq_slots;
    slot = (StageSeqSlot *)(Sound_slot_track - 4); /* the same table, walked beside its handles */
    for (i = 0; i < 4; slot++, i++, handle += 4) {
        if (*handle != -1 && slot->kind != -1) {
            volume = state->seqVolume * state->seqFade / 127;
            if (slot->kind == 0) {
                SsSeqSetVol(*handle, volume, volume);
            } else {
                SsSepSetVol(*handle, slot->sepIndex, volume, volume);
            }
        }
    }
    bits = ~0x400;
    Sound_flags &= bits;
    if (state->reservedVoices != state->reservedVoicesSet) {
        func_80070974(0, state->reservedVoices);
        SsSetReservedVoice(state->reservedVoices);
    }
    state->reservedVoicesSet = state->reservedVoices;
    reverb = state->reverb;
    switch (state->reverbStep) {
    case 0:
        if (reverb != state->reverbSet) {
            SsUtSetReverbType(reverb[0]);
            SsUtReverbOn();
            state->reverbTimer = 0x1E;
            state->reverbStep++;
        }
        break;
    case 1:
        if (--state->reverbTimer == 0) {
            if (reverb[0] != 0) {
                SsUtSetReverbDepth(reverb[2], reverb[2]);
                SsSetRVol(reverb[1], reverb[1]);
            }
            state->reverbStep = 0;
            state->reverbSet = reverb;
        }
        break;
    }
}

/* Keys off one SPU voice, through the sound library. */
void Sound_voice_off(s16 voice) {
    SsUtKeyOffV(voice);
}

/* Keys off SPU voices 15-23, the ones left to sound effects, so music goes on. */
void Sound_effect_off_all(void) {
    SpuSetKey(0, 0xFF8000);
}

/* Stops the sequence in each of the 4 music slots, SEQ or SEP track, without
 * closing it. */
void Sound_seq_stop_all(void) {
    s32 i;
    s16 *handlep;
    u8 *trackp;
    s16 handle;
    s8 kind;

    handlep = Sound_seq_slots;
    for (i = 0; i < 4; i++, handlep += 4) {
        trackp = &Sound_slot_track[i * 8];
        handle = *handlep;
        if (handle != -1) {
            kind = ((s8 *)trackp)[-2];
            if (kind != -1) {
                if (kind == 0) {
                    SsSeqStop(handle);
                } else {
                    SsSepStop(handle, *trackp);
                }
            }
        }
    }
}
