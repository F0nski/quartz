#ifndef QUARTZ_SEQ_H
#define QUARTZ_SEQ_H
#include "project.h"
#include "gen.h"

#define Q_CLICK_TRACK Q_TRACKS          /* q_event.track of a metronome click: note 1 on a bar's first beat */
#define SEQ_QUEUE 64                    /* per track */
enum { EV_LEGATO = 1, EV_ACCENT = 2, EV_REPEAT = 8, EV_NOLOCK = 16, EV_NOFUNC = 32, EV_GHOST = 64 };   /* EV_REPEAT: a
   ratchet's hits after the first; 4: EV_LATCH; NOLOCK, NOFUNC: SPARK skips the step's p-locks, its BEND; GHOST: a
   generator's ghost note */
/* from: an EV_LEGATO note-on's tied note, which it replaces; 0 otherwise */
/* offset: in the block (shorter than 65536 frames); gate: a planned note-on's length in 64 frames (the BEND curve's),
   0 unknown (tied, the keyboard's) */
typedef struct { uint16_t offset; uint8_t track, note, vel, on, pat, step, flags, from; uint16_t gate; } q_event;
typedef char q_event_size[sizeof(q_event) == 12 ? 1 : -1];   /* the event queues' size */

/* Fields are private to seq.c. */
typedef struct {
    uint64_t next_i;            /* the next step starts at next_i + next_r / den frames: frame next_i + (next_r > 0) */
    uint32_t next_r;            /* 0 <= next_r <= den: = den only right after a re-anchor, < den after an advance */
    uint32_t num, den;          /* frames per step, num / den, for tempo and div below */
    int tempo, div;             /* tempo 0 = none yet */
} q_clock;
/* gate: a note-on's note-off, frames after; a tied note-on's note-off waits in the queue at the end of time */
typedef struct { uint64_t at; uint32_t gate; q_event e; } q_queued;
typedef struct { int n, ons; q_queued e[SEQ_QUEUE]; } q_queue;           /* by date, offs before ons at a date */
typedef struct { int step, pat, rank; q_clock c; } q_planned;            /* a step and its clock when planned */
#define SEQ_PRINT 8
typedef struct { q_step st; uint8_t k, n; } q_print;   /* PRINT: a generator's step, rank k of a pass of n (accents: SF_ACCENT) */
typedef struct {
    q_clock x;                  /* the start of the next step not begun */
    uint32_t pos;               /* that step's place since the anchor, in 96ths of a bar: XY's row */
    int planned;                /* the step at x is planned */
    int k, row;                 /* rank in the pass; XY row */
    int pat, path;              /* taken at the wrap */
    int loops, pre, tie;        /* passes of the pattern; PRE's result; the last step planned tied a note */
    int want, seen;             /* the pattern asked, taken at the wrap; p->pattern[t] last seen: a change asks */
    int anchor;                 /* to start over at the pending launch's bar */
    int jump;                   /* seq_jump: want is taken at the next step */
    int src;                    /* the source last played + 1, 0 none yet: another one starts its generator over */
    q_planned h[2];             /* the last two steps planned, [1] the newest */
    /* the RHYTHM step functions (a STEP pattern): the rank played is (steps since the anchor - drift) mod the loop; ak
       the rank without drift; rest: steps still to stay on the step entered, ri since its entry, hl its HOLD (an
       attack every hl steps, 0 every step), ron its decision (COND, PROB); jmp: its JUMP, taken when leaving it; spk:
       SPARK's on this pass, bit 0 its p-locks skipped, bit 1 its other functions */
    int32_t drift;
    int ak;
    uint8_t rest, ri, hl, ron, jmp, spk;
} q_seq_track;
typedef struct {
    int running, click, beats, count;   /* beats since the start; count: beats of count-in */
    uint32_t rng;
    uint64_t now;                   /* absolute frame of the next block */
    int mute, seen_mute;            /* the mutes played; p->mute last seen: a change applies at once */
    uint8_t fill, tdeg;             /* (bytes, beside padmute: the RAM is full) FILL held (audio_fill): the FILL steps play,
                                       the !FILL ones not; tdeg: transpose in degrees of the scale */
    uint16_t padmute[Q_TRACKS];     /* a KIT's pads muted live (audio_pad_mute), bit n pad n + 1: their steps' notes do not
                                       play; kept over a start, never saved */
    int transpose;                  /* the live transposition (audio_transpose) of the synth tracks: semitones, or degrees of
                                       the scale when tdeg */
    int launch, lentry, bar;        /* scene pending, -1 none; its song entry, -1 by hand; its bar, -1 the next */
    int entry, started;             /* the song entry playing, -1 none; the scene launched + 1, 0 none */
    q_clock beat;
    q_seq_track t[Q_TRACKS];
    uint8_t hits[Q_TRACKS][Q_STEPS];   /* a STEP step's hits since PLAY, mod 60: where its RAMP is */
    uint16_t pass[Q_TRACKS][Q_STEPS];  /* its passes since PLAY, mod 2520 (every N of 2..9 divides it): SPARK's count */
    q_gen g[Q_TRACKS];              /* a generator pattern's state, per track */
    q_queue q[Q_TRACKS + 1];        /* [Q_CLICK_TRACK]: the clicks */
    /* a generator track's notes as they are decided (MARBLES a step ahead) with their frame: the last 16 per track, note n at
       n % 16, gcount[t] notes so far (the render writes, the main loop reads: seq_gen_notes) */
    uint8_t gnote[Q_TRACKS][16];
    uint32_t gat[Q_TRACKS][16], gcount[Q_TRACKS];
    /* PRINT (seq_print): the track + 1 whose pattern print_pat sends its next pass, from rank 0, 0 none; printing: that pass
       under way. Its steps go out in pr, pr_w so far (the render writes, the main loop reads: seq_printed) */
    int print, print_pat, printing;
    q_print pr[SEQ_PRINT];
    uint32_t pr_w;
    /* FOLLOW: each track's last step played, its root (gen_chord_root, 0 none since PLAY or a KIT) and quality (-1 none) */
    uint8_t froot[Q_TRACKS];
    int8_t fqual[Q_TRACKS];
} q_seq;

/* frames per step as num / den, exact: the FM-1's rate is 750000/17 Hz */
void seq_step_ratio(int tempo, int div, uint32_t *num, uint32_t *den);
/* count_in: the tracks start one bar later; song mode (song_on, nsong > 0) launches entry 0 then */
void seq_start(q_seq *s, const q_project *p, int count_in);
void seq_click(q_seq *s, int on);                             /* metronome events while on (and during a count-in) */
void seq_launch(q_seq *s, int scene);                         /* at the next bar while running; by hand ends the song */
void seq_jump(q_seq *s, int track, int pat);                  /* the track plays pat from its next step, at the same place */
void seq_print(q_seq *s, int track, int pat);                 /* PRINT: the generator pattern's next pass, step by step */
/* the PRINT step sent after the *seen-th: 1 and *out, *seen moves on; 0 none. More than SEQ_PRINT behind: lost */
int  seq_printed(const q_seq *s, uint32_t *seen, q_print *out);
int  seq_scene_started(q_seq *s);                             /* the scene launched since the last call, -1 none */
int  seq_song_entry(const q_seq *s);                          /* the song entry playing, -1 when not in song mode */
void seq_stop(q_seq *s, q_event *out, int *n);                /* out holds Q_TRACKS * SEQ_QUEUE */
/* Events of the next nframes, sorted by offset; what does not fit in max stays queued for the next block. */
int  seq_block(q_seq *s, const q_project *p, uint32_t nframes, q_event *out, int max);
/* a generator track's notes decided after the *seen-th, oldest first, max at most, with the frame each sounds at (low 32 bits);
   *seen moves on. More than 16 behind: the last 16 */
int  seq_gen_notes(const q_seq *s, int track, uint32_t *seen, uint8_t *notes, uint32_t *at, int max);
int  lock_find(const q_pattern *pt, int step, int param);              /* index, -1 none */
int  lock_set(q_pattern *pt, int step, int param, int value);          /* 0; -1 full (nothing written) */
void lock_del(q_pattern *pt, int step, int param);                   /* that lock, if any */
void lock_clear_step(q_pattern *pt, int step);                         /* the main loop writes; the render reads */
float seq_bar_frames(const q_seq *s);                         /* frames since the bar's first beat at the block's start; -1 stopped or counting in */
int  seq_pos(const q_seq *s, int track);                      /* step whose grid span holds the block's start; -1 stopped or counting in */
int  seq_pattern(const q_seq *s, int track);                  /* the pattern playing */
/* the nearest step to the block's start, -1 if none; micro -11..11, pat its pattern (the next one's, past a wrap) */
int  seq_locate(const q_seq *s, const q_project *p, int track, int *micro, int *pat);
int  seq_quantize(int micro, int quant);                      /* quant 0 OFF, 1 50 %, 2 100 %: micro scaled by 1, 1/2, 0, rounded toward 0 */

#endif
