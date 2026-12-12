/* QUARTZ generators: the drum map of Grids and Marbles' random rhythms and notes, one step at a time.
 *
 * Copyright (C) the QUARTZ authors. License: GPL-3.0-or-later.
 * The Grids part is a port of Mutable Instruments Grids (Emilie Gillet, GPL-3.0-or-later; the drum map is in
 * third_party/grids/map.h). The Marbles part is a port of Mutable Instruments Marbles (Emilie Gillet, MIT; the
 * distribution tables are in third_party/marbles/tables.h). No libc headers: the app's C is built freestanding. */
#include "gen.h"
#include "third_party/grids/map.h"
#include "third_party/marbles/tables.h"

#define GRIDS_STEPS GRIDS_LEN

/* the same xorshift as the sequencer's (seq_rand); gen does not depend on seq.c */
static uint32_t gen_rand(uint32_t *rng)
{
    *rng ^= *rng << 13;
    *rng ^= *rng >> 17;
    *rng ^= *rng << 5;
    return *rng;
}

/* 0..1, below 1: 24 bits */
static float gen_float(uint32_t *rng) { return (gen_rand(rng) >> 8) * (1.0f / 16777216.0f); }

void gen_marbles_draw(q_gen *g, uint32_t *rng)
{
    for (int i = 0; i < 16; i++) { g->t.loop[i] = gen_float(rng); g->x.loop[i] = gen_float(rng); }
}

void gen_reset(q_gen *g, uint32_t *rng)
{
    uint8_t listen = g->mimic.listen;   /* LISTEN is the interface's: a STOP/PLAY keeps the improvisation silent */
    __builtin_memset(g, 0, sizeof *g);
    g->mimic.listen = listen;
    gen_marbles_draw(g, rng);
    g->drum_step = 8;          /* the first step draws a drum pattern */
}

int gen_degrees(int note, uint16_t scale, int d)
{
    while (d > 0 && note < 127)
        if (scale >> (++note % 12) & 1) d--;
    while (d < 0 && note > 1)
        if (scale >> (--note % 12) & 1) d++;
    return note;
}

/* note moved d notes of the scale up, unbounded (gen_keys_chord leaves out what passes 127) */
static int scale_up(int note, uint16_t scale, int d)
{
    while (d-- > 0)
        do note++; while (!(scale >> note % 12 & 1));
    return note;
}

int gen_keys_chord(uint16_t scale, int root, int mods, uint8_t out[4])
{
    int n[4], k = 0, i, j;
    n[k++] = mods & KM_INV ? root + 12 : root;
    n[k++] = scale_up(root, scale, mods & KM_SUS4 ? 3 : mods & KM_SUS2 ? 1 : 2);
    if ((mods & (KM_7 | KM_ADD9)) != (KM_7 | KM_ADD9))   /* both: the fifth makes room */
        n[k++] = scale_up(root, scale, 4);
    if (mods & KM_7)
        n[k++] = scale_up(root, scale, 6);
    if (mods & KM_ADD9)
        n[k++] = scale_up(root, scale, 8);
    for (i = 1; i < k; i++)                 /* low to high (INV puts the root on top) */
        for (j = i; j > 0 && n[j] < n[j - 1]; j--) {
            int x = n[j]; n[j] = n[j - 1]; n[j - 1] = x;
        }
    for (i = j = 0; i < k; i++)
        if (n[i] <= 127)
            out[j++] = (uint8_t)n[i];
    return j;
}

/* CQ_*'s pitch classes above the root (bit n: n semitones); a 9th is its class, 2 */
static const uint16_t CQ_MASK[CQ_N] = {
    1 << 4 | 1 << 7, 1 << 3 | 1 << 7, 1 << 3 | 1 << 6, 1 << 4 | 1 << 8, 1 << 2 | 1 << 7, 1 << 5 | 1 << 7,
    1 << 4 | 1 << 7 | 1 << 10, 1 << 4 | 1 << 7 | 1 << 11, 1 << 3 | 1 << 7 | 1 << 10, 1 << 3 | 1 << 6 | 1 << 10,
    1 << 3 | 1 << 6 | 1 << 9, 1 << 3 | 1 << 7 | 1 << 11, 1 << 4 | 1 << 8 | 1 << 11,
    1 << 5 | 1 << 7 | 1 << 10, 1 << 2 | 1 << 7 | 1 << 10, 1 << 5 | 1 << 7 | 1 << 11, 1 << 2 | 1 << 7 | 1 << 11,
    1 << 2 | 1 << 4 | 1 << 7, 1 << 2 | 1 << 3 | 1 << 7, 1 << 2 | 1 << 5 | 1 << 7,
    1 << 2 | 1 << 4 | 1 << 10, 1 << 2 | 1 << 4 | 1 << 11, 1 << 2 | 1 << 3 | 1 << 10};   /* the 9ths: 7 + ADD9 has no 5th */

int gen_chord_quality(const uint8_t *notes, int n, int root)
{
    uint16_t m = 0;
    for (int i = 0; i < n; i++)
        if ((notes[i] - root + 120) % 12)
            m |= (uint16_t)(1u << (notes[i] - root + 120) % 12);
    for (int q = 0; q < CQ_N; q++)
        if (CQ_MASK[q] == m)
            return q;
    return -1;
}

int gen_chord_root(const uint8_t *notes, int n, int *qual)
{
    uint8_t v[8];
    int m = 0;
    for (int i = 0; i < n && m < 8; i++)
        if (notes[i]) v[m++] = notes[i];
    for (int i = 1; i < m; i++)                      /* lowest first */
        for (int j = i; j > 0 && v[j] < v[j - 1]; j--) { uint8_t x = v[j]; v[j] = v[j - 1]; v[j - 1] = x; }
    *qual = -1;
    if (!m) return -1;
    for (int i = 0; i < m && m > 1; i++)
        if ((*qual = gen_chord_quality(v, m, v[i])) >= 0) return v[i];
    return v[0];
}

int gen_loop(const q_pattern *pt)
{
    return pt->src == SRC_MARBLES ? pt->marbles.len : pt->src == SRC_LIFE || pt->src == SRC_LANES || pt->src == SRC_CHORDS || pt->src == SRC_TONNETZ || pt->src == SRC_ORBITS || pt->src == SRC_MIMIC ? LIFE_W
           : pt->src == SRC_CIPHER ? (pt->cipher.len ? pt->cipher.len : LIFE_W) : pt->src == SRC_JUKEBOX ? JUKE_STEPS : pt->grids.len;
}

/* settings 0..127 as Grids' 0..255 */
static uint8_t grids_u8(int v) { return (uint8_t)(v * 255 / 127); }

static uint8_t grids_mix(uint8_t a, uint8_t b, uint8_t bal)
{
    return (uint8_t)((a * (255 - bal) + b * bal) >> 8);
}

/* PatternGenerator::ReadDrumMap: the four nodes around (x, y), interpolated. The 8-bit truncation of x << 2 and
   y << 2 is the original's: the balance within the cell. */
static uint8_t grids_read(int step, int inst, uint8_t x, uint8_t y)
{
    static const uint8_t *const MAP[5][5] = {
        { node_10, node_8, node_0, node_9, node_11 },
        { node_15, node_7, node_13, node_12, node_6 },
        { node_18, node_14, node_4, node_5, node_3 },
        { node_23, node_16, node_21, node_1, node_2 },
        { node_24, node_19, node_17, node_20, node_22 },
    };
    int i = x >> 6, j = y >> 6, o = inst * GRIDS_STEPS + step;
    uint8_t bx = (uint8_t)(x << 2), by = (uint8_t)(y << 2);
    return grids_mix(grids_mix(MAP[i][j][o], MAP[i + 1][j][o], bx),
                     grids_mix(MAP[i][j + 1][o], MAP[i + 1][j + 1][o], bx), by);
}

int gen_grids_level(const q_grids *g, int step, int voice) { return grids_read(step % GRIDS_STEPS, voice, grids_u8(g->x), grids_u8(g->y)); }

/* PatternGenerator::EvaluateDrums */
static int grids_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, int k, uint32_t *rng, q_step *st)
{
    const q_grids *gr = &pt->grids;
    int step = k % GRIDS_STEPS, acc = 0, n = 0;
    if (step == 0)
        for (int i = 0; i < 3; i++)
            g->perturb[i] = (uint8_t)(((gen_rand(rng) & 255) * (grids_u8(gr->chaos) >> 2)) >> 8);
    int kit = p->sound[track].model == M_KIT;
    int gw = kit ? GRIDS_GHOST(gr) * 8 : 0, gp = 1 + GRIDS_GHOST_HH(gr), gvel = 0;   /* GHOST: its band's width */
    for (int i = 0; i < 3; i++) {
        int level = grids_read(step, i, grids_u8(gr->x), grids_u8(gr->y)) + g->perturb[i], thr = 255 - grids_u8(gr->dens[i]);
        if (level > 255) level = 255;
        if (level <= thr) {             /* GHOST: the part's near-hits, just under its density, softer the further under */
            if (i == gp && gr->dens[i] && level > thr - gw)
                gvel = 10 + 30 * (level - thr + gw) / gw;   /* 10..40: 8 to 20 dB under a hit */
            continue;
        }
        if (!kit && i != GRIDS_VOICE(gr) - 1) continue;
        int pad = level > 192 && GRIDS_ACC(gr, i) ? GRIDS_ACC(gr, i) : GRIDS_PAD(gr, i);   /* an accent: its own pad */
        int note = kit ? KIT_NOTE + pad : gr->note, j = 0;
        while (j < n && st->note[j] != note) j++;   /* two parts on one pad: it plays once */
        if (level > 192) acc |= 1 << j;
        if (j == n) st->note[n++] = (uint8_t)note;
    }
    if (n) { st->flags |= SF_ON; st->vel = 95; st->len = 4; st->prob = 20; }
    if (gvel) {                         /* on the part's pad, unless a part plays it */
        int note = KIT_NOTE + GRIDS_PAD(gr, gp), j = 0;
        while (j < n && st->note[j] != note) j++;
        if (j == n) {
            st->note[n++] = (uint8_t)note;
            acc |= 1 << (4 + j) | gvel << 8;
            if (n == 1) { st->flags |= SF_ON; st->vel = (uint8_t)gvel; st->len = 4; st->prob = 20; }
        }
    }
    return acc;
}

/* ---- MARBLES ---- */

const uint16_t SCALE_MASK[11] = {
    0xFFF, 0xAB5, 0x5AD, 0x6AD, 0x5AB, 0xAD5, 0x6B5, 0x56B, 0x9AD, 0x295, 0x4A9,
};

uint16_t gen_scale(const q_project *p)
{
    uint16_t m = SCALE_MASK[p->mode];
    return (uint16_t)(((m << p->tonic) | (m >> (12 - p->tonic))) & 0xFFF);
}

uint16_t gen_allowed(const q_project *p, const q_pattern *pt)
{
    uint16_t m = (uint16_t)((pt->marbles.notes[0] | pt->marbles.notes[1] << 8) & 0xFFF);
    return m ? m : gen_scale(p);
}

uint16_t gen_kept(uint16_t allowed, int tonic, int steps)
{
    static const uint8_t STRENGTH[12] = { 0, 7, 4, 3, 10, 11, 2, 5, 9, 8, 1, 6 };
    int n = 0;
    for (int i = 0; i < 12; i++) n += allowed >> i & 1;
    int keep = n - steps * (n - 1) / 127, kept = 0;
    for (int i = 0; i < 12 && keep; i++) {
        int c = (tonic + STRENGTH[i]) % 12;
        if (allowed >> c & 1) { kept |= 1 << c; keep--; }
    }
    return (uint16_t)kept;
}

int gen_quantize(int note, uint16_t allowed, int tonic, int steps)
{
    int kept = gen_kept(allowed, tonic, steps);
    int best = 0, dist = 1 << 30;
    for (int c = 1; c < 128; c++) {       /* upward: a tie keeps the lower note. From 1: note 0 is no note */
        int d = c > note ? c - note : note - c;
        if ((kept >> (c % 12) & 1) && d < dist) { best = c; dist = d; }
    }
    return best;
}

static int gen_round(float v) { return (int)(v < 0 ? v - 0.5f : v + 0.5f); }

/* stmlib::Interpolate, on a table of 0..1 in 16 bits (tables.h) */
static float interpolate(const uint16_t *table, float index, float size)
{
    index *= size;
    int i = (int)index;
    return ((float)table[i] + (float)(table[i + 1] - table[i]) * (index - i)) * (1.0f / 65535.0f);
}

/* BetaDistributionSample (distributions.h) */
static float beta_sample(float uniform, float spread, float bias)
{
    int flip = bias > 0.5f;
    if (flip) { uniform = 1.0f - uniform; bias = 1.0f - bias; }
    bias *= (5 - 1) * 2.0f;
    spread *= 9 - 1;
    int bi = (int)bias, si = (int)spread;
    float bf = bias - bi, sf = spread - si;
    int cell = bi * (9 + 1) + si, offset = 0;
    /* the lower and upper 5 % use finer tables */
    if (uniform <= 0.05f) { offset = 128 + 1; uniform *= 20.0f; }
    else if (uniform >= 0.95f) { offset = 2 * (128 + 1); uniform = (uniform - 0.95f) * 20.0f; }
    float x1y1 = interpolate(distributions_table[cell] + offset, uniform, 128);
    float x2y1 = interpolate(distributions_table[cell + 1] + offset, uniform, 128);
    float x1y2 = interpolate(distributions_table[cell + 9 + 1] + offset, uniform, 128);
    float x2y2 = interpolate(distributions_table[cell + 9 + 2] + offset, uniform, 128);
    float y1 = x1y1 + (x2y1 - x1y1) * sf;
    float y2 = x1y2 + (x2y2 - x1y2) * sf;
    float y = y1 + (y2 - y1) * bf;
    return flip ? 1.0f - y : y;
}

/* RandomSequence::NextValue, without the shift register mode */
static float dejavu_next(q_dejavu *s, int len, float d, uint32_t *rng)
{
    float p = (2.0f * d - 1.0f) * (2.0f * d - 1.0f);
    int mutate = gen_float(rng) < p;
    if (mutate && d <= 0.5f) {
        s->loop[s->head] = gen_float(rng);
        s->head = (s->head + 1) % 16;
        s->step = len - 1;
    } else if (mutate) {
        s->step = (int)(gen_float(rng) * len);
    } else {
        s->step = (s->step + 1) % len;
    }
    return s->loop[(s->head + 16 - len + s->step) % 16];
}

static const uint8_t DIVIDER_PATTERNS[17][2][2] = {
    { { 1, 1 }, { 1, 1 } }, { { 1, 1 }, { 2, 1 } }, { { 1, 2 }, { 1, 1 } }, { { 1, 1 }, { 4, 1 } },
    { { 1, 2 }, { 2, 1 } }, { { 1, 1 }, { 3, 2 } }, { { 1, 4 }, { 4, 1 } }, { { 1, 4 }, { 2, 1 } },
    { { 1, 2 }, { 3, 2 } }, { { 1, 1 }, { 8, 1 } }, { { 1, 1 }, { 3, 1 } }, { { 1, 3 }, { 1, 1 } },
    { { 1, 1 }, { 5, 4 } }, { { 1, 2 }, { 5, 4 } }, { { 1, 1 }, { 6, 1 } }, { { 1, 3 }, { 2, 1 } },
    { { 1, 1 }, { 16, 1 } },
};
static const uint8_t DIVIDER_LEN[17] = { 1, 1, 2, 1, 2, 2, 4, 4, 2, 1, 1, 3, 4, 4, 1, 3, 1 };
static const uint8_t FIXED_DIVIDER_PATTERNS[17][2][2] = {
    { { 8, 1 }, { 1, 8 } }, { { 6, 1 }, { 1, 6 } }, { { 4, 1 }, { 1, 4 } }, { { 3, 1 }, { 1, 3 } },
    { { 2, 1 }, { 1, 2 } }, { { 3, 2 }, { 2, 3 } }, { { 4, 3 }, { 3, 4 } }, { { 5, 4 }, { 4, 5 } },
    { { 1, 1 }, { 1, 1 } },
    { { 4, 5 }, { 5, 4 } }, { { 3, 4 }, { 4, 3 } }, { { 2, 2 }, { 3, 2 } }, { { 1, 2 }, { 2, 1 } },
    { { 1, 3 }, { 3, 1 } }, { { 1, 4 }, { 4, 1 } }, { { 1, 6 }, { 6, 1 } }, { { 1, 8 }, { 8, 1 } },
};
static const uint8_t FIXED_DIVIDER_LEN[17] = { 8, 6, 4, 3, 2, 6, 12, 20, 1, 20, 12, 6, 2, 3, 4, 6, 8 };

static const uint8_t DRUM_PATTERNS[18][8] = {
    { 1, 0, 0, 0, 2, 0, 0, 0 }, { 0, 0, 1, 0, 2, 0, 0, 0 },
    { 1, 0, 1, 0, 2, 0, 0, 0 }, { 0, 0, 1, 0, 2, 0, 0, 2 },
    { 1, 0, 1, 0, 2, 0, 1, 0 }, { 0, 2, 1, 0, 2, 0, 0, 2 },
    { 1, 0, 0, 0, 2, 0, 1, 0 }, { 0, 2, 1, 0, 2, 0, 1, 2 },
    { 1, 0, 0, 1, 2, 0, 0, 0 }, { 0, 2, 1, 1, 2, 0, 1, 2 },
    { 1, 0, 0, 1, 2, 0, 1, 0 }, { 0, 2, 1, 1, 2, 2, 1, 2 },
    { 1, 0, 0, 1, 2, 0, 1, 2 }, { 0, 2, 0, 1, 2, 0, 1, 2 },
    { 1, 0, 1, 1, 2, 0, 1, 2 }, { 2, 0, 1, 2, 0, 1, 2, 0 },
    { 1, 2, 1, 1, 2, 0, 1, 2 }, { 2, 0, 1, 2, 0, 1, 2, 2 },
};

enum { T_COMPLEMENTARY_BERNOULLI, T_CLUSTERS, T_DRUMS, T_INDEPENDENT_BERNOULLI, T_DIVIDER, T_THREE_STATES, T_MARKOV };

/* TGenerator::GenerateMarkov */
static int markov(q_gen *g, float bias, float d, int len, const float *u, float pr)
{
    int bits = 0, p = g->markov_ptr;
    float b = 1.5f * bias - 0.5f;
    g->markov[p] = 0;
    for (int i = 0; i < 2; i++) {
        int mask = 1 << i;
        int periodic = g->markov[(p + 8) % 16] & mask;
        int simultaneous = g->markov[(p + 8) % 16] & ~mask;
        int dense = g->markov[(p + 1) % 16] & mask;
        int alternate = g->markov[(p + 4) % 16] & ~mask;
        float logit = -1.5f;
        logit += g->streak[i] > 24 ? 10.0f : 0.0f;
        logit += 8.0f * __builtin_fabsf(b) * (periodic ? b : -b);
        logit -= 2.0f * (simultaneous ? b : -b);
        logit -= 1.0f * (dense ? b : 0.0f);
        logit += 1.0f * (alternate ? b : 0.0f);
        if (logit < -10.0f) logit = -10.0f;
        if (logit > 10.0f) logit = 10.0f;
        int state = u[i] < 1.0f / (1.0f + __builtin_expf(-logit));
        if (d >= pr) state = g->markov[(p + len) % 16] & mask;
        if (state) { bits |= mask; g->streak[i] = 0; }
        else g->streak[i]++;
    }
    g->markov[p] |= (uint8_t)bits;
    g->markov_ptr = (p + 16 - 1) % 16;
    return bits;
}

/* TGenerator's DIVIDER and CLUSTERS: the pulses of t1 and t3 at this step, in rat[] (0 = silent) */
static void divider(q_gen *g, int clusters, float bias, float u0, int *rat)
{
    if (--g->div_left <= 0) {
        int len;
        if (!clusters) {
            int i = (int)(bias * 17);
            if (i > 16) i = 16;
            __builtin_memcpy(g->div_pat, FIXED_DIVIDER_PATTERNS[i], sizeof g->div_pat);
            len = FIXED_DIVIDER_LEN[i];
        } else {
            float strength = __builtin_fabsf(bias - 0.5f) * 2.0f, u = u0;
            u *= (u + strength * strength * (1.0f - u));
            u *= strength;
            int i = (int)(u * 17);
            int sw = bias < 0.5f;
            __builtin_memcpy(g->div_pat[0], DIVIDER_PATTERNS[i][sw], 2);
            __builtin_memcpy(g->div_pat[1], DIVIDER_PATTERNS[i][!sw], 2);
            len = DIVIDER_LEN[i];
        }
        g->div_left = len;
        g->div_n = 0;
    }
    int n = g->div_n++;
    for (int i = 0; i < 2; i++) {
        int p = g->div_pat[i][0], q = g->div_pat[i][1];
        int c = ((n + 1) * p + q - 1) / q - (n * p + q - 1) / q;   /* ceilings: a 1/q ratio fires on step 0 */
        rat[i] = c > 4 ? 4 : c;
    }
}

/* One clock of TGenerator (t1 bit 0, t3 bit 1; t2 is the clock) and, when the step plays, one draw of
   OutputChannel::GenerateNewVoltage. */
static int marbles_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, uint32_t *rng, q_step *st)
{
    const q_marbles *m = &pt->marbles;
    /* 63 and 64 both mean the centre: the loop is frozen there, never mutated */
    float bias = m->bias / 127.0f, d = m->dejavu == 63 || m->dejavu == 64 ? 0.5f : m->dejavu / 127.0f;
    int len = m->len;

    /* RandomSequence::NextVector: pulse widths (unused), u[0], u[1], p, jitter. 24 bits keep them below 1. */
    float x[6];
    uint32_t w = (uint32_t)(dejavu_next(&g->t, len, d, rng) * 4294967296.0f);
    for (int i = 0; i < 6; i++) { x[i] = (w >> 8) * (1.0f / 16777216.0f); w = w * 1664525u + 1013904223u; }
    const float *u = x + 2;
    /* X draws on every step, even when its note is not played, so that T and X loop together */
    float xu = dejavu_next(&g->x, len, d, rng);

    int bits = 0, rat[2] = { 1, 1 };
    switch (m->mode) {
    case T_COMPLEMENTARY_BERNOULLI:
        bits = u[0] > bias ? 1 : 2;
        break;
    case T_INDEPENDENT_BERNOULLI:
        bits = (u[0] > bias) | (!(u[1] > bias)) << 1;
        break;
    case T_THREE_STATES: {
        float p_none = 0.75f - __builtin_fabsf(bias - 0.5f);
        float threshold = p_none + (1.0f - p_none) * (0.25f + bias * 0.5f);
        if (u[0] > p_none) bits = u[0] > threshold ? 1 : 2;
        break;
    }
    case T_DRUMS:
        if (++g->drum_step >= 8) {
            g->drum_step = 0;
            float du = u[0] * 2.0f * __builtin_fabsf(bias - 0.5f);
            g->drum_index = (int)(18 * du);
            if (bias <= 0.5f) g->drum_index -= g->drum_index % 2;
        }
        bits = DRUM_PATTERNS[g->drum_index][g->drum_step];
        break;
    case T_MARKOV:
        bits = markov(g, bias, d, len, u, x[4]);
        break;
    default:
        divider(g, m->mode == T_CLUSTERS, bias, u[0], rat);
        bits = (rat[0] > 0) | (rat[1] > 0) << 1;
        break;
    }

    int ratchet = 1, n = 0;
    if (p->sound[track].model == M_KIT) {
        /* t1, t2, t3 on pads 1, 2, 3. A step has one ratchet: when t1 and t3 both ratchet, the larger count. */
        if (bits & 1) { st->note[n++] = KIT_NOTE; ratchet = rat[0]; }
        st->note[n++] = KIT_NOTE + 1;
        if (bits & 2) { st->note[n++] = KIT_NOTE + 2; if (rat[1] > ratchet) ratchet = rat[1]; }
    } else {
        int out = m->tout == 2 ? 1 : bits & (m->tout == 1 ? 1 : 2);
        if (!out) return 0;
        if (m->tout != 2) ratchet = rat[m->tout == 3];
        float spread = m->spread / 127.0f, xbias = m->xbias / 127.0f;
        float degenerate = 1.25f - spread * 25.0f, bernoulli = spread * 25.0f - 23.75f;
        degenerate = degenerate < 0.0f ? 0.0f : degenerate > 1.0f ? 1.0f : degenerate;
        bernoulli = bernoulli < 0.0f ? 0.0f : bernoulli > 1.0f ? 1.0f : bernoulli;
        float v = beta_sample(xu, spread, xbias);
        v += degenerate * (xbias - v);
        v += bernoulli * ((xu >= 1.0f - xbias ? 0.999999f : 0.0f) - v);
        st->note[n++] = (uint8_t)gen_quantize(m->note + gen_round(v * m->range * 12), gen_allowed(p, pt), p->tonic,
                                              m->steps);
    }
    float j = m->jitter / 127.0f;
    st->flags |= SF_ON | (uint8_t)((ratchet - 1) << 3);
    st->vel = 100; st->prob = 20;
    st->len = p->sound[track].model == M_KIT ? 4 : (uint8_t)(1 << m->gate);   /* a KIT keeps 4: its X page, GATE's, is hidden */
    st->micro = (int8_t)gen_round((2.0f * x[5] - 1.0f) * j * j * j * j * 11.0f);
    return 0;      /* Marbles has no accent */
}

/* LIFE: Conway's Game of Life on a 16 x 8 torus, read a column per step */

static uint16_t rotl16(uint16_t v, int n) { return (uint16_t)(v << n | v >> (16 - n)); }

/* B3/S23: a cell is born with 3 living neighbours, survives with 2 or 3 */
static void life_next(const uint16_t in[LIFE_H], uint16_t out[LIFE_H])
{
    for (int r = 0; r < LIFE_H; r++) {
        uint16_t nb[8], row[3] = { in[(r + LIFE_H - 1) % LIFE_H], in[r], in[(r + 1) % LIFE_H] };
        int n = 0;
        for (int i = 0; i < 3; i++) {
            nb[n++] = rotl16(row[i], 1);
            nb[n++] = rotl16(row[i], 15);
            if (i != 1) nb[n++] = row[i];
        }
        uint16_t res = 0;
        for (int c = 0; c < LIFE_W; c++) {
            int cnt = 0;
            for (int i = 0; i < 8; i++) cnt += nb[i] >> c & 1;
            if (cnt == 3 || (cnt == 2 && (in[r] >> c & 1))) res |= (uint16_t)(1u << c);
        }
        out[r] = res;
    }
}

/* a grid drawn with the run's own xorshift; a cell lives with probability dens / 127 x 0.55 */
static void life_draw(q_life_run *l)
{
    uint32_t lim = (uint32_t)l->dens * 72657u;      /* 0.55 x 2^24 / 127 */
    for (int r = 0; r < LIFE_H; r++) {
        uint16_t v = 0;
        for (int c = 0; c < LIFE_W; c++)
            if ((gen_rand(&l->rng) >> 8) < lim) v |= (uint16_t)(1u << c);
        l->grid[r] = v;
    }
    __builtin_memcpy(l->born, l->grid, sizeof l->born);
    __builtin_memset(l->prev, 0, sizeof l->prev);
    __builtin_memset(l->mut, 0, sizeof l->mut);
    l->stuck = 0;
}

void gen_life_seed(q_life_run *l, int seed, int dens)
{
    l->seed = (uint8_t)seed, l->dens = (uint8_t)dens, l->seeded = 1;
    l->rng = ((uint32_t)seed * 2654435761u ^ (uint32_t)dens * 40503u ^ 0x9e3779b9u) | 1;
    life_draw(l);
}

/* NOTE in the scale, then r degrees of the scale up; above 127, the scale's last note below */
int gen_life_note(int note, uint16_t scale, int tonic, int r)
{
    int n = gen_quantize(note, scale, tonic, 0);
    while (r > 0) {
        int m = n + 1;
        while (m <= 127 && !(scale >> (m % 12) & 1)) m++;
        if (m > 127) break;
        n = m, r--;
    }
    return n;
}

int gen_life_rows(const q_life *l, int kit, const uint16_t grid[LIFE_H], int col, uint8_t rows[4])
{
    int cap = kit && l->poly > 3 ? 3 : l->poly, n = 0, band = -1;
    for (int r = 0; r < LIFE_H && n < cap; r++) {
        if (!(grid[r] >> col & 1)) continue;
        if (kit && l->map) {
            int b = r < 3 ? 0 : r < 6 ? 1 : 2;
            if (b == band) continue;
            band = b;
        }
        rows[n++] = (uint8_t)r;
    }
    return n;
}

static void life_generation(q_life_run *l, const q_life *s)
{
    uint16_t next[LIFE_H];
    life_next(l->grid, next);
    int empty = 1, same0 = 1, same1 = 1;
    for (int r = 0; r < LIFE_H; r++) {
        empty &= !next[r];
        same0 &= next[r] == l->grid[r];
        same1 &= next[r] == l->prev[0][r];
    }
    __builtin_memset(l->mut, 0, sizeof l->mut);
    for (int i = (s->mut * 6 + 63) / 127; i > 0; i--) {
        int c = (int)(gen_rand(&l->rng) % LIFE_W), r = (int)(gen_rand(&l->rng) % LIFE_H);
        next[r] |= (uint16_t)(1u << c);
        l->mut[r] |= (uint16_t)(1u << c);
    }
    l->gens++;
    if (!s->mut && (empty || same0 || same1)) {
        if (s->autos && s->dens) {      /* the run's next draw: SEED stays (DENS 0 would draw it empty again) */
            l->reseeds++;
            life_draw(l);
            return;
        }
        l->stuck = 1;
    } else {
        l->stuck = 0;
    }
    __builtin_memcpy(l->prev[1], l->prev[0], sizeof l->prev[1]);
    __builtin_memcpy(l->prev[0], l->grid, sizeof l->prev[0]);
    for (int r = 0; r < LIFE_H; r++) l->born[r] = (uint16_t)(next[r] & ~l->grid[r]);
    __builtin_memcpy(l->grid, next, sizeof l->grid);
}

static int life_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, int k, q_step *st)
{
    q_life_run *l = &g->life;
    const q_life *s = &pt->life;
    if (!l->seeded) {
        gen_life_seed(l, s->seed, s->dens);
    } else if (k == 0) {
        if (l->seed != s->seed || l->dens != s->dens) {
            l->reseeds++;
            gen_life_seed(l, s->seed, s->dens);
            l->tours = 0;
        } else if (++l->tours >= 1 << s->gen) {
            l->tours = 0;
            life_generation(l, s);
        }
    }
    int kit = p->sound[track].model == M_KIT, acc = 0;
    uint8_t rows[4];
    int n = gen_life_rows(s, kit, l->grid, k, rows);
    if (!n) return 0;
    int nb = 0;
    for (int i = 0; i < n; i++) {
        int r = rows[i], j;
        uint8_t note = (uint8_t)(!kit ? gen_life_note(s->note, gen_scale(p), p->tonic, r)
                                      : KIT_NOTE + (s->map ? (r < 3 ? 0 : r < 6 ? 1 : 2) : r));
        for (j = 0; j < nb && st->note[j] != note; j++) {}   /* near 127 rows clamp to one note: once */
        if (j == nb) st->note[nb++] = note;
        if (l->born[r] >> k & 1) acc |= 1 << j;
    }
    st->flags |= SF_ON;
    st->vel = 95; st->len = 4; st->prob = 20;
    return acc;
}

/* LANES */

int gen_lanes_degree(int note, uint16_t scale, int tonic, int pitch)
{
    int best = 0, dist = 1000;
    for (int d = 0; d < 16; d++) {
        int n = gen_life_note(note, scale, tonic, d), e = n > pitch ? n - pitch : pitch - n;
        if (e < dist) best = d, dist = e;           /* strictly nearer: a tie keeps the lower */
    }
    return best;
}

/* the step lanes_n: each lane's head is lanes_n mod its length; the heads never go back at the tour's end */
static int lanes_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, q_step *st)
{
    static const uint8_t LEN[5] = { 2, 4, 8, 16, 32 }, VEL[4] = { 40, 70, 100, 100 };
    const q_lanes *l = &pt->lanes;
    uint32_t c = g->lanes_n++;
    int v[L_N];
    for (int i = 0; i < L_N; i++) v[i] = lanes_get(l, i, (int)(c % (uint32_t)lanes_len(l, i)));
    if (!v[L_TRIG]) return 0;
    int n;
    if (p->sound[track].model == M_KIT) n = KIT_NOTE + v[L_NOTE];
    else {
        n = gen_life_note(l->note, gen_scale(p), p->tonic, v[L_NOTE]);
        for (int o = v[L_OCT] - 2; o > 0 && n + 12 <= 127; o--) n += 12;   /* an octave out of range: the one that fits */
        for (int o = v[L_OCT] - 2; o < 0 && n - 12 >= 1; o++) n -= 12;
    }
    st->flags = SF_ON; st->note[0] = (uint8_t)n;
    st->len = LEN[v[L_DUR]]; st->vel = VEL[v[L_VEL]]; st->prob = 20;
    return v[L_VEL] == 3;
}

/* CHORDS */

/* SMOOTH: t[0..n-1] (ascending) moved to the inversion and octave nearest the last strike, the bass within a fifth of t[0]'s
   (no drift loop after loop); a tie: the lower. CHORDS and TONNETZ. */
static void voice_smooth(int t[4], int n, const uint8_t *prev, int nprev)
{
    int i, j;
    int best[4], cost = 1 << 30, sum = 0;
    for (int inv = 0; inv < n; inv++)
        for (int o = -2; o <= 1; o++) {
            int v[4], ok = 1, cs = 0, s = 0;
            int low = 127;
            for (i = 0; i < n; i++) {
                v[i] = t[i] + (i < inv ? 12 : 0) + 12 * o;
                ok &= v[i] >= 1 && v[i] <= 127;
                if (v[i] < low) low = v[i];
            }
            ok &= low >= t[0] - 7 && low <= t[0] + 7;   /* the bass within a fifth of the root: no drift loop after loop */
            if (!ok) continue;
            for (i = 0; i < n; i++) {
                int e = 1000;
                for (j = 0; j < nprev; j++) { int x = v[i] > prev[j] ? v[i] - prev[j] : prev[j] - v[i]; if (x < e) e = x; }
                cs += e, s += v[i];
            }
            if (cs < cost || (cs == cost && s < sum)) {
                cost = cs, sum = s;
                for (i = 0; i < n; i++) best[i] = v[i];
            }
        }
    if (cost < 1 << 30)
        for (i = 0; i < n; i++) t[i] = best[i];
    for (i = 1; i < n; i++)
        for (j = i; j > 0 && t[j - 1] > t[j]; j--) { int x = t[j]; t[j] = t[j - 1]; t[j - 1] = x; }
}

int gen_chord_notes(const q_project *p, const q_chords *c, int slot, int poly, const uint8_t *prev, int nprev, uint8_t out[4])
{
    static const uint8_t STACK[CS_N][4] = {{0, 2, 4, 0}, {0, 2, 4, 6}, {0, 1, 4, 0}, {0, 3, 4, 0}};
    static const uint8_t KEEP[4] = {0, 1, 3, 2};             /* under POLY: root, third (or sus), seventh, fifth */
    int ch = c->ch[slot], d = CH_DEG(ch), sz = CH_SIZE(ch), m = sz == CS_SEVENTH ? 4 : 3, n = 0, t[4], i, j;
    uint16_t sc = gen_scale(p);
    for (i = 0; i < 4 && n < poly; i++)
        if (KEEP[i] < m) t[n++] = gen_life_note(c->note, sc, p->tonic, d + STACK[sz][KEEP[i]]);
    for (i = 1; i < n; i++)
        for (j = i; j > 0 && t[j - 1] > t[j]; j--) { int x = t[j]; t[j] = t[j - 1]; t[j - 1] = x; }
    if (c->voice && nprev)
        voice_smooth(t, n, prev, nprev);
    for (i = 0; i < n; i++) out[i] = (uint8_t)t[i];
    return n;
}

/* a strike of nn notes (ascending) into st, remembered in last: held until the next strike, STRUM in flags, the bar's first
   strike accented on every note. CHORDS and TONNETZ. */
static int strike_fill(q_step *st, const uint8_t *out, int nn, int rate, int strum, int step, uint8_t last[4], uint8_t *nlast)
{
    for (int i = 0; i < nn; i++) st->note[i] = last[i] = out[i];
    *nlast = (uint8_t)nn;
    st->flags = (uint8_t)(SF_ON | strum << 5);
    st->len = (uint8_t)(128 >> rate); st->vel = 100; st->prob = 20;
    return step == 0 ? (1 << nn) - 1 : 0;
}

/* the step chords.n: a strike on every 16 / strikes step of the bar, the chord (n / 16) mod LEN */
static int chords_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, int k, q_step *st)
{
    const q_chords *c = &pt->chords;
    if (!g->chords.n)                   /* the source set mid-tour: its bars line up with the tour */
        g->chords.n = (uint32_t)k;
    uint32_t n = g->chords.n++;
    int step = (int)(n % 16), every = 16 >> c->rate, poly = p->sound[track].poly ? p->sound[track].poly : 1;
    if (p->sound[track].model == M_KIT || step % every)
        return 0;
    uint8_t out[4];
    int nn = gen_chord_notes(p, c, (int)(n / 16 % c->len), poly, g->chords.last, g->chords.nlast, out);
    return strike_fill(st, out, nn, c->rate, c->strum, step, g->chords.last, &g->chords.nlast);
}

/* TONNETZ */

static int tz_pc(int i, int j) { return ((7 * i + 4 * j) % 12 + 12) % 12; }

q_tz gen_tz_move(q_tz s, int op)
{
    if (op == TZ_P) s.j = (int16_t)(s.j + (s.m ? 1 : -1));
    else if (op == TZ_R) s.i = (int16_t)(s.i + (s.m ? 1 : -1));
    if (op != TZ_STAY) s.m ^= 1;
    return s;
}

void gen_tz_pcs(q_tz s, int base, uint8_t pcs[3])
{
    int r = s.m ? tz_pc(s.i, s.j + 1) : tz_pc(s.i, s.j);
    pcs[0] = (uint8_t)((r + base + 24) % 12);
    pcs[1] = (uint8_t)((r + (s.m ? 3 : 4) + base + 24) % 12);
    pcs[2] = (uint8_t)((r + 7 + base + 24) % 12);
}

static int tz_in_scale(q_tz s, uint16_t scale, int base)
{
    uint8_t x[3];
    gen_tz_pcs(s, base, x);
    return (scale >> x[0] & 1) && (scale >> x[1] & 1) && (scale >> x[2] & 1);
}

q_tz gen_tz_step(q_tz s, int op, int in_scale, uint16_t scale, int base)
{
    if (op == TZ_STAY || !in_scale)
        return gen_tz_move(s, op);
    for (int t = 0; t < 3; t++) {
        q_tz n = gen_tz_move(s, 1 + (op - 1 + t) % 3);
        if (tz_in_scale(n, scale, base)) return n;
    }
    return s;
}

void gen_tz_start(const q_project *p, const q_tonnetz *t, q_tz *s, int *base)
{
    uint16_t sc = gen_scale(p);
    int r = gen_life_note(t->note, sc, p->tonic, 0), third = gen_life_note(t->note, sc, p->tonic, 2) - r, m;
    if (third == 3 || third == 4)       /* a diminished triad starts minor */
        m = third == 3;
    else {                              /* no third in the scale (a pentatonic): the quality with more notes in it */
        int maj = (sc >> (r + 4) % 12 & 1) + (sc >> (r + 7) % 12 & 1), min = (sc >> (r + 3) % 12 & 1) + (sc >> (r + 7) % 12 & 1);
        m = min > maj;
    }
    *s = (q_tz){0, 0, (uint8_t)m};
    *base = ((r - (m ? 4 : 0)) % 12 + 12) % 12;      /* the minor (0, 0)'s root is the lattice's 4 */
    if (t->scale && !tz_in_scale(*s, sc, *base))     /* IN SCALE and out: its first neighbour in the scale (P, L, R) */
        for (int op = TZ_P; op <= TZ_R; op++) {
            q_tz n = gen_tz_move(*s, op);
            if (tz_in_scale(n, sc, *base)) { *s = n; break; }
        }
}

/* the step tonnetz.n: a bar's chord from the walk, struck as CHORDS does */
static int tonnetz_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, int k, uint32_t *rng, q_step *st)
{
    const q_tonnetz *t = &pt->tonnetz;
    q_tonnetz_run *r = &g->tonnetz;
    int fresh = !r->n;
    if (fresh)                          /* the source set mid-tour: its bars line up with the tour */
        r->n = (uint32_t)k;
    uint32_t n = r->n++;
    int step = (int)(n % 16), b = (int)(n / 16);
    if (fresh || step == 0) {
        int rr = t->ret ? (b - 1) % (t->len + 1) : (b - 1) % t->len;
        r->chaos_hit = 0;
        if (b == 0 || fresh || (t->ret && rr == t->len)) {   /* the start, or RETURN */
            int base;
            gen_tz_start(p, t, &r->cur, &base);
            r->base = (int8_t)base, r->applied = -1;
        } else {
            int op = TZ_OP(t, rr);
            q_tz written = gen_tz_step(r->cur, op, t->scale, gen_scale(p), r->base);
            if (t->chaos && (int)(gen_rand(rng) >> 8 & 127) < t->chaos) {   /* CHAOS: one of the other two (a stay: any) */
                int x = (int)(gen_rand(rng) >> 8);
                op = op == TZ_STAY ? 1 + x % 3 : 1 + (op - 1 + 1 + x % 2) % 3;
            }
            r->cur = gen_tz_step(r->cur, op, t->scale, gen_scale(p), r->base);
            r->chaos_hit = (uint8_t)(r->cur.i != written.i || r->cur.j != written.j || r->cur.m != written.m);   /* swapped, and it shows */
            if (r->cur.i > 9000 || r->cur.i < -9000)     /* far: back by 12 columns or 3 rows, the same pitch classes */
                r->cur.i = (int16_t)(r->cur.i % 12);
            if (r->cur.j > 9000 || r->cur.j < -9000)
                r->cur.j = (int16_t)(r->cur.j % 3);
            r->applied = (int8_t)rr;
        }
    }
    if (p->sound[track].model == M_KIT || step % (16 >> t->rate))
        return 0;
    uint8_t x[3], out[4];
    int poly = p->sound[track].poly ? p->sound[track].poly : 1, nn = poly < 3 ? poly : 3, v[4], i, j;
    gen_tz_pcs(r->cur, r->base, x);
    int root = t->note + (x[0] - t->note % 12 + 12) % 12;         /* ROOT: the root in the octave from NOTE */
    for (i = 0; i < nn; i++) v[i] = root + (x[i] - x[0] + 12) % 12;
    while (v[nn - 1 < 2 ? nn - 1 : 2] > 127 || root > 127)
        for (i = 0, root -= 12; i < nn; i++) v[i] -= 12;
    for (i = 1; i < nn; i++)
        for (j = i; j > 0 && v[j - 1] > v[j]; j--) { int y = v[j]; v[j] = v[j - 1]; v[j - 1] = y; }
    if (t->voice && r->nlast)
        voice_smooth(v, nn, r->last, r->nlast);
    for (i = 0; i < nn; i++) out[i] = (uint8_t)v[i];
    return strike_fill(st, out, nn, t->rate, t->strum, step, r->last, &r->nlast);
}

/* ORBITS */

/* the step orbits_n: each moon passing plays its note; two or more together, all accented */
static int orbits_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, q_step *st)
{
    const q_orbits *o = &pt->orbits;
    int hits = gen_orbits_hits(o, g->orbits_n++), nb = 0, kit = p->sound[track].model == M_KIT;
    uint16_t sc = gen_scale(p);
    for (int m = 0; m < o->moons; m++)
        if (hits >> m & 1)
            st->note[nb++] = (uint8_t)(kit ? KIT_NOTE + o->val[m] : gen_life_note(o->note, sc, p->tonic, o->val[m]));
    if (!nb)
        return 0;
    st->flags = SF_ON; st->len = 4; st->vel = 100; st->prob = 20;
    return nb > 1 ? (1 << nb) - 1 : 0;
}

/* CIPHER: bytebeat (viznut, 2011), a formula per step. All unsigned 32-bit; a shift by its value mod 32, as JavaScript
   does (the bank was searched there; in C a shift of 32 or more is undefined); a divisor of 0 becomes 1. The
   parentheses are C's (and JavaScript's) precedence of the formulas as written in the spec. */

static inline uint32_t sr(uint32_t x, uint32_t s) { return x >> (s & 31u); }
static inline uint32_t dz(uint32_t x) { return x ? x : 1u; }

typedef uint32_t (*cipher_fn)(uint32_t t, uint32_t a, uint32_t b, uint32_t c);
static uint32_t cf_classic(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return t * (sr(t, a) | sr(t, b)); }
static uint32_t cf_sierpin(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)b, (void)c; return t & sr(t, a); }
static uint32_t cf_forty2(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return t * ((a * 4 + 2) & sr(t, b)); }
static uint32_t cf_lace(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t & sr(t, a)) | sr(t, b); }
static uint32_t cf_knot(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return t * (sr(t, a) & sr(t, b)); }
static uint32_t cf_gear(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t * a) & sr(t, b); }
static uint32_t cf_beacon(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t * a) | sr(t, b); }
static uint32_t cf_melody(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t * (sr(0xCA98u, sr(t, a) & 14) & 15)) | sr(t, b); }
static uint32_t cf_drift(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return ((t * a) & sr(t, b)) | ((t * 3) & sr(t, c)); }
static uint32_t cf_tide(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return t * ((sr(t, a) | sr(t, b)) & 63 & sr(t, c)); }
static uint32_t cf_motor(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return (sr(t, a) | t | sr(t, sr(t, b))) * c + (sr(t, 11) & 7); }
static uint32_t cf_storm(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return t * (t ^ (t + (sr(t, a) | 1)) ^ sr((t - 1280) ^ t, b)); }
static uint32_t cf_mesh(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return ((t * a) & sr(t, b)) | sr(t, c); }
static uint32_t cf_dig(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t & sr(t, a)) - sr(t, b); }
static uint32_t cf_flip(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return sr(t, a) ^ (t << (b & 7)); }
static uint32_t cf_swell(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return sr(t * (sr(t, a) & (b * 4 + 3)), sr(t, c) & 3); }
static uint32_t cf_stairs1(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return t * ((sr(t, a) | sr(t, b)) & 25 & sr(t, c)); }
static uint32_t cf_stairs2(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return (t & sr(t, a)) * (sr(t, b) | sr(t, c)); }
static uint32_t cf_ladder(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return t * (sr(t, a) & sr(t, b) & 123 & sr(t, c)); }
static uint32_t cf_terrace(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return t * ((sr(t, a) | sr(t, b)) & 82 & sr(t, c)); }
static uint32_t cf_weave(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return sr(t, a) * sr(t, b); }
static uint32_t cf_chime(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return ((t * 9) & sr(t, a)) | ((t * 5) & sr(t, b)) | ((t * 3) & sr(t, c)); }
static uint32_t cf_spiral(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return sr(t * (sr(t, a) % 16), sr(t, b) & 3); }
static uint32_t cf_coil(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t * sr(t, a)) & sr(t, b); }
static uint32_t cf_chaos(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return t | (t % dz(a * 17 + 1)) | (t % dz(b * 17 + 2)); }
static uint32_t cf_spark(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t * sr(t, a)) ^ sr(t, b); }
static uint32_t cf_flint(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t ^ sr(t, a)) * sr(t, b); }
static uint32_t cf_quad(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return sr(t * t, a) & sr(t, b); }
static uint32_t cf_modulo(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return (t * sr(t, a)) % dz(b * 16 + 1); }
static uint32_t cf_xor(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { (void)c; return sr(t, a) ^ (t * b); }
static uint32_t cf_fractal(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return ((t * sr(t, a)) | sr(t, b)) ^ sr(t, c); }
static uint32_t cf_glitch(uint32_t t, uint32_t a, uint32_t b, uint32_t c) { return (t * (sr(t, a) ^ sr(t, b))) & (c * 16 + 15); }

/* PULSE, DRIFT, STAIRS, CHAOS: eight each, PRESET's order */
static const cipher_fn CIPHER_FN[CIPHER_N] = {
    cf_classic, cf_sierpin, cf_forty2, cf_lace, cf_knot, cf_gear, cf_beacon, cf_melody,
    cf_drift, cf_tide, cf_motor, cf_storm, cf_mesh, cf_dig, cf_flip, cf_swell,
    cf_stairs1, cf_stairs2, cf_ladder, cf_terrace, cf_weave, cf_chime, cf_spiral, cf_coil,
    cf_chaos, cf_spark, cf_flint, cf_quad, cf_modulo, cf_xor, cf_fractal, cf_glitch};
const q_cipher_def CIPHER_DEF[CIPHER_N] = {
    {"CLASSIC", 5, 8, 0, 38, 28, 2}, {"SIERPIN", 8, 0, 0, 126, 45, 1}, {"FORTY2", 10, 10, 0, 55, 203, 2}, {"LACE", 8, 4, 0, 95, 102, 2},
    {"KNOT", 8, 4, 0, 1, 9, 2}, {"GEAR", 5, 7, 0, 126, 47, 2}, {"BEACON", 3, 6, 0, 62, 23, 2}, {"MELODY", 9, 8, 0, 7, 57, 2},
    {"DRIFT", 5, 7, 10, 127, 29, 3}, {"TIDE", 12, 8, 4, 1, 9, 3}, {"MOTOR", 6, 15, 10, 55, 13, 3}, {"STORM", 15, 10, 0, 7, 11, 2},
    {"MESH", 3, 6, 10, 125, 67, 3}, {"DIG", 5, 9, 0, 31, 19, 2}, {"FLIP", 6, 1, 0, 5, 215, 2}, {"SWELL", 9, 5, 13, 76, 105, 3},
    {"STAIRS 1", 9, 13, 6, 31, 27, 3}, {"STAIRS 2", 12, 4, 8, 110, 23, 3}, {"LADDER", 11, 8, 3, 25, 11, 3}, {"TERRACE", 3, 9, 8, 66, 7, 3},
    {"WEAVE", 4, 8, 0, 113, 171, 2}, {"CHIME", 4, 7, 10, 119, 10, 3}, {"SPIRAL", 9, 13, 0, 109, 108, 2}, {"COIL", 7, 4, 0, 15, 11, 2},
    {"CHAOS", 15, 15, 0, 5, 57, 2}, {"SPARK", 9, 3, 0, 69, 6, 2}, {"FLINT", 4, 8, 0, 4, 12, 2}, {"QUAD", 9, 4, 0, 127, 17, 2},
    {"MODULO", 8, 11, 0, 57, 45, 2}, {"XOR", 5, 3, 0, 5, 3, 2}, {"FRACTAL", 7, 9, 5, 43, 6, 3}, {"GLITCH", 5, 9, 15, 120, 31, 3}};

uint8_t gen_cipher_byte(const q_cipher *c, uint32_t n)
{
    uint32_t t = (uint32_t)c->start * 256u + n * c->speed;
    return (uint8_t)CIPHER_FN[c->formula % CIPHER_N](t, c->a, c->b, c->c);
}

void gen_cipher_preset(q_cipher *c, int formula)
{
    const q_cipher_def *d = &CIPHER_DEF[formula];
    c->formula = (uint8_t)formula, c->a = d->a, c->b = d->b, c->c = d->c, c->start = d->start, c->speed = d->speed;
}

/* the byte decides the step: bits 5-7 against DENS (round(dens x 8 / 127) levels play), bit 4 the accent, bits 0-3
   the degree (a KIT: the pad) */
static int cipher_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, int k, q_step *st)
{
    const q_cipher *c = &pt->cipher;
    /* with LEN, the formula's step is the sequencer's (k: LEN changed while playing keeps step 0 on the loop's start);
       in FREE, its own count runs on. cipher_n: the next step, for the scene */
    uint32_t n = c->len ? (uint32_t)k % c->len : g->cipher_n;
    int v = gen_cipher_byte(c, n);
    g->cipher_n = c->len ? (n + 1) % c->len : n + 1;
    if ((v >> 5) >= (c->dens * 8 + 63) / 127)
        return 0;
    if (p->sound[track].model == M_KIT) {
        st->note[0] = (uint8_t)(KIT_NOTE + (v & 15));
    } else {
        uint16_t sc = gen_scale(p);
        st->note[0] = (uint8_t)gen_life_note(c->note, sc, p->tonic, (v & 15) * c->range * __builtin_popcount(sc) / 16);
    }
    st->flags = SF_ON; st->len = 4; st->vel = 100; st->prob = 20;
    return v >> 4 & 1;
}

/* MIMIC */

int gen_mimic_gap(uint32_t ms, uint32_t step_ms, int lo)
{
    uint32_t g = ms / step_ms + (ms % step_ms * 2 >= step_ms);
    return g > 7 ? 7 : (int)g < lo ? lo : (int)g;
}

void gen_mimic_learn(q_mimic *m, int note, int gap)
{
    if (m->n)
        m->ev[m->n - 1][1] = (uint8_t)gap;
    if (m->n == MIMIC_EV) {
        for (int i = 1; i < MIMIC_EV; i++)    /* (no libc: no memmove) */
            m->ev[i - 1][0] = m->ev[i][0], m->ev[i - 1][1] = m->ev[i][1];
        m->n--;
    }
    m->ev[m->n][0] = (uint8_t)note, m->ev[m->n][1] = 1;
    m->n++;
}

/* place i holds cur's note and, at order 2, prev's before it (the phrase is a loop) */
static int mimic_match(const q_mimic *m, int c, int p, int i, int o)
{
    return m->ev[i][0] == m->ev[c][0] && (o < 2 || m->ev[(i + m->n - 1) % m->n][0] == m->ev[p][0]);
}

/* the place after cur: with DRIFT's chance anywhere, else the one after a matching place drawn at random (none at ORDER
   2: order 1, which cur itself matches) */
static int mimic_next(const q_mimic *m, q_mimic_run *r, int *jump)
{
    int n = m->n, c = r->cur, p = r->prev, o = p >= 0 ? m->order : 1, nb = 0, i;
    *jump = 0;
    if (c < 0)
        return 0;
    if (gen_rand(&r->rng) % 127 < m->drift) {
        *jump = 1;
        return (int)(gen_rand(&r->rng) % (uint32_t)n);
    }
    for (; !nb; o--)
        for (i = 0; i < n; i++) nb += mimic_match(m, c, p, i, o);
    int pick = (int)(gen_rand(&r->rng) % (uint32_t)nb);
    for (o++, i = 0; ; i++)
        if (mimic_match(m, c, p, i, o) && pick-- == 0)
            return (i + 1) % n;
}

/* the step r->n: the events whose wait ends, chained on the same step while their gap is 0 (4 at most) */
static int mimic_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, q_step *st)
{
    const q_mimic *m = &pt->mimic;
    q_mimic_run *r = &g->mimic;
    uint32_t n = r->n++;
    if (r->listen || !m->n)
        return 0;
    if (!r->seeded || r->seed != m->seed || (m->loop && n % m->loop == 0)) {
        r->rng = m->seed * 2654435761u | 1u;
        r->seed = m->seed, r->seeded = 1;
        if (m->loop && n % m->loop == 0)
            r->cur = r->prev = -1, r->wait = 0;
    }
    if (n == 0)
        r->cur = r->prev = r->from = -1;
    if (r->cur >= m->n) r->cur = -1;
    if (r->prev >= m->n) r->prev = -1;
    if (r->wait > 1) {
        r->wait--;
        return 0;
    }
    int kit = p->sound[track].model == M_KIT, nb = 0, ne = 0, jump;
    r->jumps = 0;
    do {
        int e = mimic_next(m, r, &jump);
        if (!nb) r->from = r->cur;
        r->prev = r->cur, r->cur = (int8_t)e;
        int note = m->ev[e][0], k;
        note = kit ? KIT_NOTE + ((note - KIT_NOTE) % 16 + 16) % 16 : note;
        r->wait = m->ev[e][1];
        for (k = 0; k < nb && st->note[k] != note; k++) {}
        if (k < nb) continue;           /* already on the step: once (the walk still moves on) */
        st->note[nb] = (uint8_t)note;
        r->last[nb] = (uint8_t)e, r->jumps |= (uint8_t)(jump << nb);
        nb++;
    } while (!r->wait && ++ne < 4);
    if (!r->wait) r->wait = 1;          /* 4 events on the step: the next one on the next step */
    r->nlast = (uint8_t)nb, r->at = n;
    st->flags = SF_ON; st->len = 4; st->vel = 100; st->prob = 20;
    return 0;
}

/* ---- JUKEBOX ---- */

#include "jukebox_data.h"

const uint8_t JUKE_NOTCH[JUKE_GROOVES] = { 0, 18, 36, 54, 73, 91, 109, 127 };
const uint8_t JUKE_PART[16] = { 0, 1, 2, 2, 1, 1, 3, 3, 3, 0, 1, 2, 3, 3, 2, 2 };

static int juke_lev(const q_juke_groove *g, int pad, int step)
{
    for (int i = 0; i < g->n; i++)
        if (g->lane[i].pad == pad) return g->lane[i].lev[step >> 2] >> 2 * (step & 3) & 3;
    return 0;
}

static uint32_t juke_hash(uint32_t a)
{
    a ^= a >> 16; a *= 0x7feb352du; a ^= a >> 15; a *= 0x846ca68bu; a ^= a >> 16;
    return a;
}

/* a case's fixed weight, 0..255: the order the cases change in as a knob turns */
static int juke_w(int pad, int step, int style, int k) { return (int)(juke_hash((uint32_t)(pad | step << 4 | style << 9 | k << 13)) & 255); }

/* the notch below VARIATION (0..6) and how far to the next, 0..256 */
static int juke_k(int var, int *f)
{
    int k = 0;
    while (k < 6 && var >= JUKE_NOTCH[k + 1]) k++;
    *f = 256 * (var - JUKE_NOTCH[k]) / (JUKE_NOTCH[k + 1] - JUKE_NOTCH[k]);
    return k;
}

/* DENSITY below 64 takes the ghosts out (64 to 32) then the hits (32 to 0), never the accents; CHAOS: per loop, a hit
   out at chaos / 400, a ghost in at chaos / 800, never the kick on the beats. in: the case may take a ghost */
static int juke_shape(const q_jukebox *j, int lv, int w, int pad, int step, uint32_t seed, int in)
{
    if (j->dens < 64 && ((lv == 1 && j->dens <= 32 + w / 8) || (lv == 2 && j->dens <= w / 8))) lv = 0;
    if (j->chaos && !(pad == 0 && step % 4 == 0)) {
        uint32_t h = juke_hash(seed ^ (uint32_t)(pad | step << 4) * 0x9E3779B9u);
        if (lv && h % 400 < j->chaos) lv = 0;
        else if (!lv && in && (h >> 12) % 800 < j->chaos) lv = 1;
    }
    return lv;
}

/* the groove after the blend: the next one on a notch, else the one after the two blended (the last at the end) */
static int juke_above(int k, int f) { return !f ? k + 1 : k + 2 < JUKE_GROOVES ? k + 2 : JUKE_GROOVES - 1; }

int gen_juke_level(const q_jukebox *j, int pad, int step, uint32_t seed)
{
    const q_juke_groove *gs = JUKE[j->style];
    int f, k = juke_k(j->var, &f), w = juke_w(pad, step, j->style, k);
    int lo = juke_lev(&gs[k], pad, step), hi = juke_lev(&gs[k + 1], pad, step), lv = f > w ? hi : lo;
    if (j->dens > 64 && !lv && juke_lev(&gs[juke_above(k, f)], pad, step) && (j->dens - 64) * 256 > w * 63)
        lv = 1;                         /* above 64: the next groove's cases come in as ghosts, all in at 127 */
    return juke_shape(j, lv, w, pad, step, seed, lo || hi);
}

int gen_juke_fill_level(const q_jukebox *j, int pad, int step, uint32_t seed)
{
    if (JUKE_PART[pad] == 2)            /* the hats keep the groove's: a drummer's foot stays on them through a fill */
        return gen_juke_level(j, pad, step, seed);
    return juke_shape(j, juke_lev(&JUKE[j->style][JUKE_GROOVES], pad, step & 15), juke_w(pad, step, j->style, JUKE_GROOVES),
                      pad, step, seed, 1);
}

/* the pads a groove (or its fill) can play: its lanes' */
static uint32_t juke_pads(const q_juke_groove *g)
{
    uint32_t m = 0;
    for (int i = 0; i < g->n; i++) m |= 1u << g->lane[i].pad;
    return m;
}

/* the 2-bar groove on step k (the sequencer's, so it lines up); its bars count from the loop's start. FILL N: the
   bar N - 1 mod N plays the fill in place of the groove's second bar; FILL held (q_seq's) too. A KIT: a note a pad,
   at most 3, the lowest pads; a synth: PART's pads, one note at NOTE */
static int jukebox_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, int k, uint32_t *rng, q_step *st)
{
    const q_jukebox *j = &pt->jukebox;
    if ((g->juke_n & (JUKE_STEPS - 1u)) != (uint32_t)k)   /* SOURCE or DIV changed while playing: the bars follow k */
        g->juke_n = (g->juke_n & ~(JUKE_STEPS - 1u)) + (uint32_t)k;
    uint32_t n = g->juke_n++;
    int step = k % JUKE_STEPS, f, kk = juke_k(j->var, &f);
    if (step == 0 || !g->juke_seed) g->juke_seed = gen_rand(rng) | 1;
    int bar = (int)(n / 16), N = 1 << j->fill, fill = g->fill || (j->fill && bar % N == N - 1);
    const q_juke_groove *gs = JUKE[j->style], *fg = &gs[JUKE_GROOVES];
    const uint32_t HATS = 1u << 2 | 1u << 3 | 1u << 11 | 1u << 14 | 1u << 15;   /* JUKE_PART's HAT */
    uint32_t pads = juke_pads(&gs[kk]) | juke_pads(&gs[kk + 1]) | (j->dens > 64 ? juke_pads(&gs[juke_above(kk, f)]) : 0);
    if (fill)                           /* the fill's hits, then the groove's hats: a tom roll is never cut by a hat */
        pads = (juke_pads(fg) & ~HATS) | (pads & HATS) << 16;
    int kit = p->sound[track].model == M_KIT, acc = 0, nn = 0, gvel = 0, top = 0, ghosts = 0;
    for (int i = 0; i < 32 && nn < 3; i++) {
        int pad = i & 15;
        if (!(pads >> i & 1)) continue;
        int w = juke_w(pad, step, j->style, fill && i < 16 ? JUKE_GROOVES : kk);
        int lv = fill ? gen_juke_fill_level(j, pad, step, g->juke_seed) : gen_juke_level(j, pad, step, g->juke_seed);
        if (!lv) continue;
        if (!kit && JUKE_PART[pad] != j->part) continue;   /* a synth: PART's pads only */
        if (lv == 1 && !gvel) gvel = 10 + 30 * w / 255;     /* 10..40: as ATLAS's GHOST */
        if (!kit) {
            if (lv > top) top = lv;
            continue;
        }
        if (lv == 3) acc |= 1 << nn;
        if (lv == 1) acc |= 1 << (4 + nn), ghosts++;
        st->note[nn++] = (uint8_t)(KIT_NOTE + pad);
    }
    if (!kit && top) {
        st->note[0] = j->note;
        nn = 1, ghosts = top == 1;
        acc = top == 3 ? 1 : top == 1 ? 1 << 4 : 0;
    }
    if (!nn) return 0;
    if (ghosts) acc |= gvel << 8;
    st->flags = SF_ON; st->len = 4; st->prob = 20;
    st->vel = (uint8_t)(ghosts == nn ? gvel : 95);          /* all ghosts: the step's VEL is theirs (PRINT) */
    st->micro = (int8_t)(step & 1 ? (fill ? fg : &gs[kk])->swing : 0);
    return acc;
}

int gen_step(q_gen *g, const q_project *p, int track, const q_pattern *pt, int k, uint32_t *rng, q_step *st)
{
    __builtin_memset(st, 0, sizeof *st);
    if (pt->src == SRC_GRIDS) return grids_step(g, p, track, pt, k, rng, st);
    if (pt->src == SRC_LIFE) return life_step(g, p, track, pt, k, st);
    if (pt->src == SRC_LANES) return lanes_step(g, p, track, pt, st);
    if (pt->src == SRC_CHORDS) return chords_step(g, p, track, pt, k, st);
    if (pt->src == SRC_TONNETZ) return tonnetz_step(g, p, track, pt, k, rng, st);
    if (pt->src == SRC_ORBITS) return orbits_step(g, p, track, pt, st);
    if (pt->src == SRC_MIMIC) return mimic_step(g, p, track, pt, st);
    if (pt->src == SRC_CIPHER) return cipher_step(g, p, track, pt, k, st);
    if (pt->src == SRC_JUKEBOX) return jukebox_step(g, p, track, pt, k, rng, st);
    return marbles_step(g, p, track, pt, rng, st);
}
