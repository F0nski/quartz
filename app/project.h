#ifndef QUARTZ_PROJECT_H
#define QUARTZ_PROJECT_H
#include <stdint.h>

#define Q_TRACKS 4
#define Q_STEPS 64
#define Q_PATTERNS 8
#define Q_LOCKS 128
#define Q_SCENES 8
#define Q_SONG 32
#define Q_VERSION 21                /* q_project.version: the saved layout */
#define Q_PADS 16
#define M_KIT 24                   /* q_sound.model: the 16-pad kit */
#define KIT_NOTE 36                /* a KIT's note: KIT_NOTE + pad */
#define Q_SR 44117.647f            /* exactly 24 000 000 / 544 = 750000/17 Hz; the timing uses the ratio (seq.c) */

enum { DIV_32, DIV_16T, DIV_16, DIV_8T, DIV_8, DIV_4T, DIV_4, DIV_2, DIV_1, DIV_N };

enum { SF_ON = 1, SF_SLIDE = 2, SF_ACCENT = 4 };          /* q_step.flags; bits 3-4: ratchet - 1; bits 5-7: STRUM */
#define SF_STRUM(s) ((s)->flags >> 5 & 7)                  /* a step's notes STRUM_TICKS apart, lowest first */
/* STRUM 0..7: the time between a chord's notes, in 1/4800 of a step; fine steps first, up to half a step */
static const uint16_t STRUM_TICKS[8] = { 0, 200, 400, 600, 800, 1200, 1800, 2400 };
#define STEP_RATCHET(s) ((((s)->flags >> 3) & 3) + 1)
enum { CD_NONE, CD_FIRST, CD_NFIRST, CD_PRE, CD_NPRE, CD_FILL, CD_NFILL };   /* q_step.cond < 16; else A:B: A = cond & 15, B = cond >> 4 */
enum { LK_HARM, LK_TIMB, LK_MORPH, LK_DECAY, LK_TUNE, LK_GLIDE,
       LK_ATK, LK_DEC, LK_SUS, LK_REL, LK_FTYPE, LK_CUT, LK_RES, LK_ENVAMT,
       LK_SHAPE, LK_RATE, LK_DEPTH, LK_DEST, LK_AMODE, LK_AOCT, LK_ADIV, LK_AGATE,
       LK_I1, LK_I2, LK_I3, LK_IMIX, LK_DSEND, LK_RSEND, LK_PAN, LK_LEVEL,
       LK_SHAPE2, LK_RATE2, LK_DEPTH2, LK_DEST2,
       LK_PTUNE, LK_PHARM, LK_PTIMB, LK_PDECAY, LK_N };   /* lockable q_sound fields, then a KIT's pads' (every pad of the
                                                             step: q_pad's tune, harm, timb, decay); LK_N <= 64: audio.c's lk_mask */
enum { LK_PUNCH_LO = LK_N, LK_PUNCH_HI, LK_TPUNCH_LO, LK_TPUNCH_HI };   /* a step's punch-ins, not q_sound fields: white keys
                                    1-8 and 9-16, bit k = key k + 1; on the mix (PUNCH), on the pattern's track (TPUNCH) */
enum { LK_PULSE = LK_TPUNCH_HI + 1, LK_HOLD, LK_JUMP };   /* a STEP step's RHYTHM functions (black key 8): absent = OFF;
                                    PULSE, HOLD 1-9 or RH_RND; JUMP one of J_* */
#define RH_RND 10
enum { J_START = 1, J_S5, J_S9, J_S13, J_FWD, J_BACK, J_FB, J_STAY, J_ALIGN, J_RND };
enum { LK_RAMPU = LK_JUMP + 1, LK_RAMPD, LK_RAND, LK_TONAL };   /* a synth STEP step's PITCH functions (black key 9), 1-10:
                                    RAMP UP / DOWN, RANDOM: N = 2 + (v - 1) % 5 notes over v <= 5 ? 1 : 3 octaves; TONALITY T_* */
enum { T_IGNORE = 1, T_OCT, T_5TH, T_3RD, T_UP, T_DOWN, T_SNAP33, T_SNAP66, T_SNAP100 };
enum { LK_BEND = LK_TONAL + 1 };   /* a STEP step's BEND (black key 10), one of B_*: a curve over the note, 2 scale degrees */
enum { B_DOWNUP = 1, B_UPDOWN, B_BUMPDN, B_BUMPUP, B_SPROUT, B_SPRIN, B_FADEDN, B_FADEUP, B_RND1, B_RND2 };
enum { LK_SPARKP = LK_BEND + 1, LK_SPARKC };   /* a STEP step's SPARK (black key 11): its p-locks (PARAM), its other
                                                  step functions (FUNC) on one pass in 2..9 (value 1..8), or RND */
#define SPARK_RND 9
#define SF_MAX(param) ((param) == LK_TONAL ? T_SNAP100 : (param) >= LK_SPARKP ? SPARK_RND : 10)   /* a step function lock's
                                                                                               highest value */
enum { IT_OFF, IT_DRIVE, IT_FOLD, IT_CRUSH, IT_CHORUS, IT_PHASER, IT_RING, IT_COMB, IT_FILTER, IT_TAPE, IT_N };   /* q_sound.itype: the insert */
enum { FT_LP, FT_HP, FT_BP };
enum { LS_SIN, LS_TRI, LS_SAW, LS_SQR, LS_SH };
enum { LD_HARM, LD_TIMB, LD_MORPH, LD_PITCH, LD_CUT, LD_RES, LD_LEVEL, LD_PAN, LD_INS };   /* PAN, INS (the insert's K1): per
                                                                                         track, not per voice (audio.c) */
enum { AM_OFF, AM_UP, AM_DOWN, AM_UPDN, AM_RAND, AM_ORDER };
#define LRATE_SYNC 12              /* q_sound.lrate 0..11: synced to the tempo; 12..75: free */
/* note[1..3] 0 = none; vel 1..127; len 1..64 eighths of a step; prob 0..20 (x 5 %); micro -11..11 (24ths) */
typedef struct { uint8_t note[4], vel, len, prob, cond, flags; int8_t micro; } q_step;
typedef struct { uint8_t step, param, value; } q_lock;    /* value: the q_sound field's byte (tune as uint8_t) */
enum { PATH_FWD, PATH_REV, PATH_PINGPONG, PATH_SNAKE, PATH_COLUMNS, PATH_SPIRAL, PATH_RANDOM, PATH_XY, PATH_N };
/* XY: xlen, ylen 1..4, ydiv a DIV_* (the X clock is div) */
enum { SRC_STEP, SRC_GRIDS, SRC_MARBLES, SRC_LIFE, SRC_LANES, SRC_CHORDS, SRC_TONNETZ, SRC_ORBITS, SRC_MIMIC, SRC_CIPHER, SRC_JUKEBOX, SRC_N };         /* q_pattern.src: where the notes come from */
/* 0..127 except voice 1..3, note 1..127 (0 is no note), pad 0..15 (a KIT: the pad each part plays), len 1..32 (the map's
   first len steps loop) */
typedef struct { uint8_t x, y, chaos, dens[3], voice, note, pad[3], len; } q_grids;
#define GRIDS_LEN 32                /* the drum map's steps: len's top and default */
/* packed in bits a new pattern leaves at 0: voice bits 0-1 VOICE 1..3, bits 2-5 GHOST 0..15, bit 6 the part GHOST follows
   (0 SN, 1 HH); pad[i] bits 0-3 the part's pad, bits 4-7 its accent pad (0 SAME) */
#define GRIDS_VOICE(g) ((g)->voice & 3)
#define GRIDS_GHOST(g) ((g)->voice >> 2 & 15)
#define GRIDS_GHOST_HH(g) ((g)->voice >> 6 & 1)
#define GRIDS_PAD(g, i) ((g)->pad[i] & 15)
#define GRIDS_ACC(g, i) ((g)->pad[i] >> 4)
/* 0..127 except tout 1..3, len 1..16, note 1..127, mode 0..6, range 1..4, gate 0..5 (1/8 to 4 steps: 1 << gate eighths);
 * notes: pitch classes allowed (bit n = C + n), 0 = the project's scale */
typedef struct { uint8_t tout, len, mode, bias, jitter, dejavu, spread, xbias, steps, note, range; uint8_t notes[2]; uint8_t gate; } q_marbles;
/* poly 1..4, note 1..127, map 0 PADS / 1 BANDS, seed and dens 0..127, autos 0..1, gen 0..3 (1, 2, 4, 8 tours), mut 0..127 */
typedef struct { uint8_t poly, note, map, seed, dens, autos, gen, mut; } q_life;
enum { L_TRIG, L_NOTE, L_OCT, L_DUR, L_VEL, L_N };   /* LANES' lanes */
/* note 1..127; nlen: lane l's length 1..16, less 1, in nibble l; trig: TRIG's cells (bit c); v: NOTE 0..15 (scale degrees; a
   KIT's pad), OCT 0..4 (-2..+2), DUR 0..4 (1/4..4 steps), VEL 0..3, a nibble a cell (cell c in byte c / 2, low first).
   Packed: 38 B a pattern, as the pool keeps its 8 KB spare (build.py) */
typedef struct { uint8_t note, nlen[3]; uint16_t trig; uint8_t v[L_N - 1][8]; } q_lanes;
static inline int lanes_len(const q_lanes *l, int i) { return (l->nlen[i >> 1] >> (i & 1) * 4 & 15) + 1; }
static inline int lanes_get(const q_lanes *l, int i, int c)
{
    return i == L_TRIG ? l->trig >> c & 1 : l->v[i - 1][c >> 1] >> (c & 1) * 4 & 15;
}
static inline void lanes_set_len(q_lanes *l, int i, int n)
{
    int s = (i & 1) * 4;
    l->nlen[i >> 1] = (uint8_t)((l->nlen[i >> 1] & ~(15 << s)) | (n - 1) << s);
}
static inline void lanes_set(q_lanes *l, int i, int c, int v)
{
    if (i == L_TRIG) {
        l->trig = (uint16_t)(v ? l->trig | 1u << c : l->trig & ~(1u << c));
        return;
    }
    int s = (c & 1) * 4;
    uint8_t *b = &l->v[i - 1][c >> 1];
    *b = (uint8_t)((*b & ~(15 << s)) | v << s);
}
enum { CS_TRIAD, CS_SEVENTH, CS_SUS2, CS_SUS4, CS_N };   /* a chord's size */
/* note 1..127, len 1..8, rate 0..4 (1, 2, 4, 8, 16 strikes a bar), strum 0..7, voice 0 ROOT / 1 SMOOTH; ch[i]: its degree
   0..6 in bits 0-2, its size in bits 3-4 */
typedef struct { uint8_t note, len, rate, strum, voice, ch[8]; } q_chords;
#define CH_DEG(c) ((c) & 7)
#define CH_SIZE(c) ((c) >> 3 & 3)
#define CH_MAKE(d, s) ((uint8_t)((d) | (s) << 3))
enum { TZ_STAY, TZ_P, TZ_L, TZ_R };                       /* TONNETZ's steps */
/* note 1..127, len 1..8, rate 0..4, strum 0..7, voice 0..1, chaos 0..127, scale 0 FREE / 1 IN SCALE, ret 0..1; seq: step i in
   bits 2i..2i+1 (TZ_*) */
typedef struct { uint8_t note, len, rate, strum, voice, chaos, scale, ret; uint16_t seq; } q_tonnetz;
/* note 1..127, moons 1..4; per 1..32, pha 0..31, val 0..15 (a scale degree; a KIT's pad - 1) */
typedef struct { uint8_t note, moons, per[4], pha[4], val[4]; } q_orbits;
/* bit m: moon m passes at step n (n mod its period = its phase mod its period); the run and the scene */
static inline int gen_orbits_hits(const q_orbits *o, uint32_t n)
{
    int hits = 0;
    for (int m = 0; m < o->moons; m++)
        if (n % o->per[m] == (uint32_t)(o->pha[m] % o->per[m])) hits |= 1 << m;
    return hits;
}
#define MIMIC_EV 32
/* n 0..MIMIC_EV, order 1..2, drift 0..127, loop 0 FREE / 1..16, seed 0..255; ev[i]: note 1..127, gap 0..7 steps to the next */
typedef struct { uint8_t n, order, drift, loop, seed; uint8_t ev[MIMIC_EV][2]; } q_mimic;
/* CIPHER: formula 0..CIPHER_N - 1, a b c 0..15, dens 0..127, len 0 FREE / 1..64, start 0..127 (t from start x 256),
 * speed 1..255 (t per step), note 1..127, range 1..4 octaves */
typedef struct { uint8_t formula, a, b, c, dens, len, start, speed, note, range; } q_cipher;
#define JUKE_STYLES 14
/* JUKEBOX: style 0..JUKE_STYLES - 1, var dens chaos 0..127, fill 0 OFF / 1..4 every 2, 4, 8, 16 bars, part 0..3 (KICK
 * SNARE HAT PERC, a synth's), note 1..127 */
typedef struct { uint8_t style, var, dens, chaos, fill, part, note; } q_jukebox;
#define TZ_OP(t, i) ((t)->seq >> 2 * (i) & 3)
#define TZ_SET(t, i, o) ((t)->seq = (uint16_t)(((t)->seq & ~(3u << 2 * (i))) | (unsigned)(o) << 2 * (i)))
typedef struct { uint8_t len, div, nlocks, path, xlen, ylen, ydiv, src; q_grids grids; q_marbles marbles; q_life life; q_lanes lanes; q_chords chords; q_tonnetz tonnetz; q_orbits orbits; q_mimic mimic; q_cipher cipher; q_jukebox jukebox; uint8_t follow; q_step steps[Q_STEPS]; q_lock locks[Q_LOCKS]; } q_pattern;
typedef struct { uint8_t used, mute, pat[Q_TRACKS]; } q_scene;
typedef struct { uint8_t scene, reps; } q_entry;          /* scene 0..7, reps 1..16 */
/* 0..127 except model 0..24, poly 1..4, tune -24..24, ftype 0..2, envamt and ldepth -64..63, lshape 0..4, ltrig 0 FREE 1 TRIG,
 * lrate 0..75, ldest 0..8 (LD_*), amode 0..5, aoct 1..4, adiv a DIV_*, agate 5..100, itype 0..9 (IT_*), pan -64..63;
 * i1..i3 the insert's knobs, imix its dry/wet, dsend and rsend the sends to the delay and the reverb; l2*: LFO 2, as l*;
 * edest: where ENV AMT sends the envelope, LD_HARM..LD_CUT (HARM, TIMB, MORPH, PITCH or the filter's CUTOFF) */
typedef struct {
    uint8_t model, poly, glide, level; int8_t tune; uint8_t harm, timb, morph, decay;
    uint8_t atk, dec, sus, rel, ftype, cutoff, res; int8_t envamt;
    uint8_t lshape, ltrig, lrate; int8_t ldepth; uint8_t ldest, amode, aoct, adiv, agate;
    uint8_t itype, i1, i2, i3, imix, dsend, rsend; int8_t pan;
    uint8_t l2shape, l2trig, l2rate; int8_t l2depth; uint8_t l2dest;
    uint8_t edest;
} q_sound;
enum { PAD_BD, PAD_SN, PAD_HH };                          /* q_pad.engine */
/* tune -24..24; the rest 0..127; chr: 0 the engine's analog sound, 127 its synthetic one (Plaits' aux) */
typedef struct { uint8_t engine; int8_t tune; uint8_t harm, timb, decay, level, chr; } q_pad;
/* tempo in whole BPM, 40..240; dtime a DIV_*, dfb rsize rtone comp duck 0..127 (the delay and reverb returns, the master's compressor and duck) */
/* q_project.keys: bit 0 IN SCALE (KEYS_ALL: the white keys play the scale's notes, the black ones nothing); bits 1-4
   SPLIT, track 1-4's (white keys 1-7 chords, 8-16 the melody); bits 5-7 the keys' STRUM */
enum { KEYS_OFF, KEYS_ALL };
#define KEYS_SCALE(p) ((p)->keys & 1)
#define KEYS_SPLIT(p, t) ((p)->keys >> (1 + (t)) & 1)
#define KEYS_STRUM(p) ((p)->keys >> 5 & 7)
typedef struct {
    uint8_t version; uint16_t tempo;
    uint8_t swing, tonic, mode, quant, click, keys, mute, song_on, nsong;   /* swing 50..75; tonic 0..11; mode 0..10;
                                                       quant 0 OFF 1 50 % 2 100 %; click bit 0 METRO, bit 1 COUNT;
                                                       keys a KEYS_*; mute bit per track */
    uint8_t dtime, dfb, rsize, rtone, comp, duck;
    uint8_t pattern[Q_TRACKS];                        /* the pattern each track is asked to play (and is edited) */
    q_sound sound[Q_TRACKS];
    q_pattern pat[Q_TRACKS][Q_PATTERNS];
    q_scene scene[Q_SCENES];
    q_entry song[Q_SONG];
    q_pad kit[Q_TRACKS][Q_PADS];
} q_project;

void project_defaults(q_project *p);
void sound_defaults(q_sound *s, q_pad *pads);   /* a new project's sound for a track, and its Q_PADS pads */
#define PRESET_N 8                  /* a model's factory sounds: EDIT held, white keys 1-8 (empty cases: none) */
/* name 1..10 of A-Z 0-9 space -; diff: {offsetof(q_sound, field), its byte} pairs over sound_defaults, ended by 0xFF;
   pads: a kit's 16, 0 for a synth */
typedef struct { const char *name; const uint8_t *diff; const q_pad *pads; } q_preset;
const q_preset *preset_get(int model, int i);   /* model 0..M_KIT, i 0..PRESET_N - 1; 0 = an empty case */
void preset_apply(q_sound *s, q_pad *pads, int model, int i);   /* *s becomes the preset, its LEVEL and PAN kept */
extern int store_project;              /* the project store_load and store_save use, 0..Q_PROJECTS - 1 */
int store_last(void);                 /* the project saved last (0 when none), to load at power-on */
int store_load(q_project *p);         /* 0 = loaded; else project_defaults and -1 */
int store_save(const q_project *p);   /* 0 = ok; -1 = refused while playing; else plat_store_save's code */
extern uint8_t chunk_buf[];           /* store.c's: one chunk, idle between a load and a save (ui.c's UNDO keeps its copy there) */

#endif
