/* No libc headers: the device builds the app's C freestanding, so the compiler's builtins stand in. */
#include "seq.h"

/* the default kit: BD SN CH OH RIM CLAP TOM x3 / TOM, the synthetic BD SN CH, CONGA COWBELL SHAKER RIDE */
static const q_pad KIT_DEFAULT[Q_PADS] = {
    { PAD_BD, -12, 72, 50, 70, 127 }, { PAD_SN, 7, 50, 60, 50, 100 }, { PAD_HH, 0, 50, 127, 20, 90 },
    { PAD_HH, 0, 50, 127, 90, 90 }, { PAD_SN, 19, 100, 100, 10, 90 }, { PAD_SN, 2, 110, 30, 40, 100 },
    { PAD_BD, -5, 10, 40, 60, 100 }, { PAD_BD, 0, 10, 40, 55, 100 }, { PAD_BD, 5, 10, 40, 50, 100 },
    { PAD_BD, -10, 90, 80, 40, 110, 127 }, { PAD_SN, 10, 80, 40, 70, 100, 127 }, { PAD_HH, 7, 30, 127, 15, 90, 127 },
    { PAD_BD, 12, 5, 60, 40, 100 }, { PAD_HH, 19, 10, 90, 15, 80 }, { PAD_HH, 0, 60, 10, 25, 80 },
    { PAD_HH, 7, 30, 110, 80, 80 },     /* the ride: high, bright and short enough for 8ths at 170 BPM */
};

/* a fresh LANES pattern plays at once: 7, 5, 3, 4, 6 cells (OCT 2 is no shift) */
static const uint8_t LANES_LEN[L_N] = { 7, 5, 3, 4, 6 };
static const uint8_t LANES_V[L_N][16] = {
    { 1, 0, 1, 1, 0, 1, 0 }, { 0, 4, 2, 5, 3 }, { 2, 2, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 }, { 1, 3, 1, 2 }, { 3, 1, 2, 1, 3, 2 } };

void sound_defaults(q_sound *s, q_pad *pads)
{
    __builtin_memset(s, 0, sizeof *s);
    s->model = 8; s->poly = 1; s->level = 100;
    s->harm = s->timb = s->morph = s->decay = 64;
    s->dec = 64; s->sus = 127; s->rel = 20; s->cutoff = 127;    /* the rest of the fields: 0 (LP, SIN, FREE, OFF...) */
    s->lrate = 5; s->ldest = LD_CUT; s->aoct = 1; s->adiv = DIV_16; s->agate = 50;
    s->l2rate = 5; s->l2dest = LD_PITCH;                        /* LFO 2: DEPTH 0, off until turned */
    s->edest = LD_CUT;
    s->i1 = s->i2 = s->i3 = 64; s->imix = 127;                  /* itype, dsend, rsend, pan: 0 (no insert, no send, centre) */
    for (int k = 0; k < Q_PADS; k++) pads[k] = KIT_DEFAULT[k];
}

/* the factory kits: each pad keeps KIT_DEFAULT's engine, its role (pad 1 the kick, 2 the snare, 3 and 4 the hats...),
   so that a pattern stays a beat from one kit to the next */
static const q_pad KIT_DRY[Q_PADS] = {   /* short and dry, the analog drums */
    { PAD_BD, -12, 80, 40, 45, 127 }, { PAD_SN, 5, 40, 70, 35, 100 }, { PAD_HH, 0, 40, 110, 15, 85 },
    { PAD_HH, 0, 40, 110, 70, 85 }, { PAD_SN, 19, 100, 110, 5, 90 }, { PAD_SN, 2, 110, 30, 30, 100 },
    { PAD_BD, -5, 10, 30, 45, 100 }, { PAD_BD, 0, 10, 30, 40, 100 }, { PAD_BD, 5, 10, 30, 35, 100 },
    { PAD_BD, -10, 90, 60, 30, 110 }, { PAD_SN, 10, 70, 50, 50, 100 }, { PAD_HH, 7, 30, 120, 10, 85 },
    { PAD_BD, 12, 5, 50, 30, 100 }, { PAD_HH, 19, 10, 90, 10, 80 }, { PAD_HH, 0, 60, 20, 20, 80 },
    { PAD_HH, 7, 30, 110, 60, 75 },
};
static const q_pad KIT_SYNTH[Q_PADS] = {   /* every pad on its synthetic engine (CHR 127): round, electronic */
    { PAD_BD, -12, 70, 60, 75, 127, 127 }, { PAD_SN, 7, 70, 50, 60, 100, 127 }, { PAD_HH, 0, 40, 127, 20, 90, 127 },
    { PAD_HH, 0, 40, 127, 85, 90, 127 }, { PAD_SN, 19, 100, 90, 10, 90, 127 }, { PAD_SN, 2, 127, 30, 45, 100, 127 },
    { PAD_BD, -5, 20, 50, 65, 100, 127 }, { PAD_BD, 0, 20, 50, 60, 100, 127 }, { PAD_BD, 5, 20, 50, 55, 100, 127 },
    { PAD_BD, -10, 100, 90, 50, 110, 127 }, { PAD_SN, 10, 90, 40, 75, 100, 127 }, { PAD_HH, 7, 30, 127, 15, 90, 127 },
    { PAD_BD, 12, 10, 70, 40, 100, 127 }, { PAD_HH, 19, 20, 100, 20, 80, 127 }, { PAD_HH, 0, 70, 20, 30, 80, 127 },
    { PAD_HH, 7, 30, 110, 80, 55, 127 },
};
static const q_pad KIT_LOFI[Q_PADS] = {   /* dull and crushed (BITCRUSH on the track), the analog and synthetic drums mixed */
    { PAD_BD, -12, 60, 30, 60, 127, 40 }, { PAD_SN, 4, 60, 80, 45, 100, 60 }, { PAD_HH, -2, 60, 90, 20, 85, 40 },
    { PAD_HH, -2, 60, 90, 80, 85, 40 }, { PAD_SN, 17, 90, 110, 10, 90 }, { PAD_SN, 0, 120, 40, 40, 100, 30 },
    { PAD_BD, -7, 10, 30, 55, 100, 60 }, { PAD_BD, -2, 10, 30, 50, 100, 60 }, { PAD_BD, 3, 10, 30, 45, 100, 60 },
    { PAD_BD, -12, 80, 70, 40, 110, 127 }, { PAD_SN, 8, 80, 40, 60, 100, 127 }, { PAD_HH, 5, 40, 110, 15, 85, 127 },
    { PAD_BD, 10, 5, 50, 35, 100, 40 }, { PAD_HH, 17, 10, 80, 15, 80, 40 }, { PAD_HH, -2, 70, 10, 25, 80 },
    { PAD_HH, 3, 40, 90, 80, 75, 40 },
};
static const q_pad KIT_IRON[Q_PADS] = {   /* metallic and driven (OVERDRIVE on the track): clanging hats, tuned-down toms */
    { PAD_BD, -14, 80, 70, 55, 66 }, { PAD_SN, 3, 90, 100, 55, 60 }, { PAD_HH, -5, 0, 60, 20, 51 },
    { PAD_HH, -5, 0, 60, 90, 51 }, { PAD_SN, 21, 127, 120, 10, 54 }, { PAD_SN, -2, 120, 20, 60, 60 },
    { PAD_BD, -9, 60, 60, 50, 60 }, { PAD_BD, -4, 60, 60, 45, 60 }, { PAD_BD, 1, 60, 60, 40, 60 },
    { PAD_BD, -12, 127, 100, 45, 66, 127 }, { PAD_SN, 6, 100, 60, 80, 60, 127 }, { PAD_HH, 3, 0, 40, 25, 51, 127 },
    { PAD_BD, 9, 40, 80, 30, 60 }, { PAD_HH, 15, 0, 70, 20, 48 }, { PAD_HH, -3, 30, 30, 30, 48 },
    { PAD_HH, 0, 10, 90, 100, 45 },
};

/* the factory sounds, by Plaits' model number: what each changes from sound_defaults (a signed field as its byte). HEX
   A-C's HARM, the chords' and ARCADE's: a choice's middle (ui.c's knob_zone) */
#define PD(f, v) (uint8_t)__builtin_offsetof(q_sound, f), (uint8_t)(v)
#define PRE(name, ...) { name, (const uint8_t[]){ __VA_ARGS__, 0xFF }, 0 }
#define PRE_KIT(name, pads, ...) { name, (const uint8_t[]){ __VA_ARGS__, 0xFF }, pads }
static const q_preset PRESETS[M_KIT + 1][PRESET_N] = {
    /* SWEEP */    { PRE("RES BASS", PD(tune, -12), PD(harm, 85), PD(timb, 40), PD(morph, 0), PD(dec, 50), PD(sus, 80), PD(rel, 15)),
                     PRE("ACID", PD(tune, -12), PD(harm, 105), PD(timb, 30), PD(morph, 0), PD(envamt, 40), PD(edest, LD_TIMB),
                         PD(sus, 40), PD(dec, 50), PD(glide, 25)),
                     PRE("DARK PAD", PD(timb, 40), PD(poly, 3), PD(atk, 70), PD(rel, 85), PD(rsend, 50)),
                     PRE("SAW STAB", PD(timb, 95), PD(sus, 0), PD(dec, 60), PD(rel, 40), PD(poly, 3), PD(dsend, 30)) },
    /* KINK */     { PRE("DEEP BASS", PD(tune, -12), PD(harm, 20), PD(timb, 30)),
                     PRE("NASAL LEAD", PD(timb, 80), PD(morph, 30), PD(glide, 20), PD(dsend, 25)),
                     PRE("HOLLOW", PD(harm, 40), PD(timb, 60), PD(morph, 110), PD(atk, 40), PD(rel, 70), PD(poly, 3), PD(rsend, 40)),
                     PRE("PLUCK", PD(harm, 50), PD(timb, 90), PD(sus, 0), PD(dec, 55), PD(rel, 45)) },
    /* HEX A */    { PRE("DEEP LOW", PD(harm, 6)),
                     PRE("ACID LINE", PD(harm, 14)),
                     PRE("BIG POLY", PD(harm, 64), PD(poly, 4), PD(rsend, 30)),
                     PRE("WINE GLASS", PD(harm, 91)) },
    /* HEX B */    { PRE("E PIANO", PD(harm, 2), PD(poly, 3), PD(rel, 50)),
                     PRE("GRAND", PD(harm, 37), PD(poly, 3), PD(rel, 60)),
                     PRE("VIBES", PD(harm, 72), PD(rsend, 30)),
                     PRE("BELLS", PD(harm, 84), PD(poly, 3), PD(rsend, 40)) },
    /* HEX C */    { PRE("STRINGS", PD(harm, 99), PD(poly, 4), PD(morph, 90), PD(atk, 40), PD(rel, 70)),
                     PRE("60S ORGAN", PD(harm, 14), PD(poly, 3)),
                     PRE("SOFT TOUCH", PD(harm, 53), PD(poly, 4), PD(rsend, 30)),
                     PRE("BRASS", PD(harm, 119), PD(poly, 3)) },
    /* BOWL */     { PRE("DEEP BASS", PD(tune, -12), PD(harm, 0), PD(timb, 0)),
                     PRE("GLASS", PD(harm, 127), PD(morph, 0), PD(sus, 0), PD(dec, 80), PD(rel, 70), PD(rsend, 40)),
                     PRE("WARM KEYS", PD(harm, 40), PD(timb, 50), PD(poly, 3), PD(sus, 50), PD(dec, 75), PD(rel, 50)),
                     PRE("ORBIT", PD(harm, 80), PD(timb, 70), PD(ldepth, 30), PD(ldest, LD_TIMB), PD(lrate, 3), PD(atk, 50),
                         PD(rel, 80), PD(poly, 3)) },
    /* ENSEMBLE */ { PRE("STRING PAD", PD(harm, 62), PD(morph, 127), PD(atk, 50), PD(rel, 70)),
                     PRE("SWELL", PD(harm, 107), PD(ldepth, 40), PD(ldest, LD_TIMB), PD(lrate, 2), PD(atk, 70), PD(rel, 80)),
                     PRE("ORGAN", PD(harm, 6), PD(timb, 100)),
                     PRE("DARK CHORD", PD(harm, 51), PD(timb, 40), PD(morph, 0), PD(rsend, 40), PD(rel, 60)) },
    /* ARCADE */   { PRE("CHIP ARP", PD(harm, 119), PD(timb, 5)),
                     PRE("WIDE ARP", PD(harm, 51), PD(timb, 90)),
                     PRE("RANDOM", PD(harm, 62), PD(timb, 122), PD(dsend, 30)),
                     PRE("OCTAVES", PD(harm, 6), PD(timb, 69)) },
    /* CREST */    { PRE("ROUND BASS", PD(tune, -12), PD(harm, 40)),
                     PRE("HARD BASS", PD(tune, -12), PD(harm, 0), PD(timb, 0), PD(morph, 127)),
                     PRE("SYNC LEAD", PD(timb, 100), PD(glide, 20), PD(dsend, 25)),
                     PRE("WARM PAD", PD(harm, 70), PD(timb, 50), PD(morph, 20), PD(poly, 3), PD(atk, 60), PD(rel, 80),
                         PD(cutoff, 90), PD(rsend, 40)) },
    /* PRISM */    { PRE("SINE BASS", PD(tune, -12), PD(timb, 0)),
                     PRE("GROWL", PD(tune, -12), PD(harm, 40), PD(timb, 110)),
                     PRE("FOLD SWEEP", PD(timb, 60), PD(ldepth, 40), PD(ldest, LD_TIMB), PD(lrate, 3)),
                     PRE("BELL TONE", PD(harm, 100), PD(timb, 80), PD(sus, 0), PD(dec, 70), PD(rel, 60), PD(rsend, 30)) },
    /* MOON */     { PRE("BELL", PD(harm, 127), PD(morph, 0), PD(sus, 0), PD(dec, 80), PD(rel, 60)),
                     PRE("FM BASS", PD(tune, -12), PD(harm, 30), PD(timb, 60), PD(sus, 0), PD(dec, 55)),
                     PRE("REED LEAD", PD(timb, 100), PD(morph, 90)),
                     PRE("GLASS PAD", PD(harm, 90), PD(timb, 40), PD(poly, 3), PD(atk, 60), PD(rel, 80), PD(rsend, 50)) },
    /* POLLEN */   { PRE("VOWEL", PD(timb, 50)),
                     PRE("TALKING", PD(ldepth, 30), PD(ldest, LD_TIMB), PD(lrate, 4)),
                     PRE("BRIGHT VOX", PD(harm, 100), PD(timb, 100)),
                     PRE("CHOIR", PD(harm, 40), PD(timb, 55), PD(poly, 3), PD(atk, 60), PD(rel, 80), PD(rsend, 50)) },
    /* FACETS */   { PRE("FLUTE", PD(harm, 30), PD(timb, 20)),
                     PRE("WIDE TONE", PD(harm, 127)),
                     PRE("WHISTLE", PD(timb, 110)),
                     PRE("SHIMMER", PD(harm, 90), PD(timb, 70), PD(ldepth, 25), PD(ldest, LD_TIMB), PD(lrate, 2), PD(atk, 50),
                         PD(rel, 80), PD(rsend, 50), PD(poly, 3)) },
    /* PIPE */     { PRE("SOFT PAD", PD(timb, 0), PD(morph, 127), PD(poly, 3), PD(atk, 50), PD(rel, 60)),
                     PRE("TEXTURE", PD(ldepth, 40), PD(ldest, LD_MORPH), PD(lrate, 2)),
                     PRE("DIGI LEAD", PD(harm, 96), PD(morph, 0)),
                     PRE("WAVE BASS", PD(tune, -12), PD(timb, 0)) },
    /* CHORALE */  { PRE("MINOR STAB", PD(harm, 51), PD(sus, 0), PD(dec, 40)),
                     PRE("LOW DRONE", PD(harm, 17), PD(timb, 0), PD(rel, 100)),
                     PRE("MAJOR 9", PD(harm, 96), PD(timb, 127)),
                     PRE("SUS PAD", PD(harm, 28), PD(atk, 60), PD(rel, 80), PD(rsend, 50)) },
    /* ORATOR */   { PRE("DEEP VOICE", PD(tune, -12), PD(harm, 0)),
                     PRE("VOWELS", PD(harm, 20), PD(ldepth, 40), PD(ldest, LD_MORPH), PD(lrate, 3)),
                     PRE("WORDS", PD(harm, 62), PD(morph, 40)),
                     PRE("TINY VOICE", PD(harm, 20), PD(timb, 110)) },
    /* CROWD */    { PRE("DRONE", PD(tune, -12), PD(timb, 127)),
                     PRE("DETUNE PAD", PD(harm, 100), PD(morph, 100), PD(poly, 2), PD(atk, 70), PD(rel, 80)),
                     PRE("SUPERSAW", PD(harm, 70), PD(timb, 100), PD(morph, 127)),
                     PRE("SWARM", PD(harm, 127), PD(ldepth, 30), PD(ldest, LD_HARM), PD(lrate, 2)) },
    /* STATIC */   { PRE("WIND", PD(morph, 127), PD(ldepth, 30), PD(ldest, LD_HARM), PD(lrate, 2)),
                     PRE("NOISE HAT", PD(harm, 127), PD(sus, 0), PD(dec, 30), PD(rel, 30)),
                     PRE("RES NOISE", PD(morph, 127)),
                     PRE("RUMBLE", PD(tune, -12), PD(harm, 0), PD(morph, 40)) },
    /* GLITTER */  { PRE("RAIN", PD(timb, 100), PD(morph, 0), PD(rel, 90)),
                     PRE("CRACKLE", PD(timb, 40), PD(morph, 100)),
                     PRE("SPARKS", PD(harm, 127), PD(timb, 90), PD(rsend, 50)),
                     PRE("DUST", PD(timb, 60), PD(dsend, 40)) },
    /* WIRE */     { PRE("PLUCK BASS", PD(tune, -12), PD(harm, 0), PD(timb, 100), PD(morph, 30)),
                     PRE("METAL BELL", PD(harm, 127), PD(timb, 100), PD(morph, 110)),
                     PRE("HARP", PD(harm, 0), PD(timb, 80), PD(morph, 90), PD(rsend, 40), PD(poly, 3)),
                     PRE("STEEL", PD(harm, 50), PD(timb, 95), PD(morph, 80)) },
    /* CHLADNI */  { PRE("MARIMBA", PD(harm, 0), PD(timb, 55), PD(morph, 50)),
                     PRE("CHIME", PD(harm, 127), PD(timb, 100), PD(morph, 127)),
                     PRE("WOOD BLOCK", PD(harm, 20), PD(timb, 100), PD(morph, 40)),
                     PRE("GONG", PD(tune, -12), PD(harm, 100), PD(timb, 60), PD(morph, 100), PD(rsend, 40)) },
    /* BASS DRUM */{ PRE("LONG BOOM", PD(harm, 60), PD(morph, 110)),
                     PRE("TIGHT KICK", PD(harm, 100), PD(morph, 30)),
                     PRE("SOFT KICK", PD(harm, 30), PD(timb, 30), PD(morph, 60)),
                     PRE("PUNCHY", PD(harm, 85), PD(timb, 40), PD(morph, 70)) },
    /* SNARE */    { PRE("TIGHT", PD(morph, 40)),
                     PRE("NOISY", PD(harm, 127), PD(morph, 50)),
                     PRE("BODY", PD(harm, 40), PD(timb, 110), PD(morph, 70)),
                     PRE("LONG", PD(harm, 64), PD(morph, 110), PD(rsend, 40)) },
    /* HI-HAT */   { PRE("CLOSED", PD(morph, 40)),
                     PRE("OPEN", PD(timb, 90), PD(morph, 110)),
                     PRE("METAL", PD(harm, 0), PD(timb, 20), PD(morph, 60)),
                     PRE("THIN", PD(harm, 110), PD(timb, 70), PD(morph, 40)) },
    /* KIT */      { PRE_KIT("DRY KIT", KIT_DRY, PD(rsend, 5)),
                     PRE_KIT("SYNTH KIT", KIT_SYNTH, PD(rsend, 20), PD(dsend, 10)),
                     PRE_KIT("LO-FI KIT", KIT_LOFI, PD(itype, IT_CRUSH), PD(i1, 80), PD(i2, 70), PD(imix, 90), PD(cutoff, 115)),
                     PRE_KIT("IRON KIT", KIT_IRON, PD(itype, IT_DRIVE), PD(i1, 40), PD(i2, 60), PD(imix, 60), PD(rsend, 40)) },
};

const q_preset *preset_get(int model, int i)
{
    const q_preset *r = &PRESETS[model][i];
    return r->name ? r : 0;
}

void preset_apply(q_sound *s, q_pad *pads, int model, int i)
{
    const q_preset *r = preset_get(model, i);
    q_sound n;
    q_pad np[Q_PADS];
    sound_defaults(&n, np);
    n.model = (uint8_t)model;
    for (const uint8_t *d = r->diff; *d != 0xFF; d += 2)
        ((uint8_t *)&n)[d[0]] = d[1];
    n.level = s->level, n.pan = s->pan;
    *s = n;
    if (r->pads)
        __builtin_memcpy(pads, r->pads, sizeof np);
}

void project_defaults(q_project *p)
{
    __builtin_memset(p, 0, sizeof *p);
    p->version = Q_VERSION;
    p->tempo = 120;
    p->swing = 50;
    p->mode = 1;                    /* MAJOR */
    p->quant = 2;
    p->dtime = DIV_8; p->dfb = 40; p->rsize = 80; p->rtone = 64;   /* comp, duck: 0 */
    for (int i = 0; i < Q_SONG; i++) p->song[i].reps = 1;   /* 1..16: what the load's clamp would make of 0 */
    for (int i = 0; i < Q_TRACKS; i++) {
        sound_defaults(&p->sound[i], p->kit[i]);
        for (int n = 0; n < Q_PATTERNS; n++) {
            q_pattern *pt = &p->pat[i][n];
            pt->len = 16; pt->div = DIV_16; pt->path = PATH_FWD;
            pt->xlen = pt->ylen = 4; pt->ydiv = DIV_4;
            pt->grids = (q_grids){ 64, 64, 0, { 64, 64, 64 }, 1, 60, { 0, 1, 2 }, GRIDS_LEN };
            pt->marbles = (q_marbles){ 1, 8, 0, 64, 0, 0, 64, 64, 0, 48, 2, { 0, 0 }, 2 };
            pt->life = (q_life){ 2, 48, 0, 0, 70, 1, 1, 0 };
            pt->orbits = (q_orbits){ 48, 3, { 8, 6, 5, 3 }, { 0, 0, 0, 0 }, { 0, 2, 4, 7 } };
            pt->cipher = (q_cipher){ 0, 0, 0, 0, 96, 16, 0, 1, 48, 2 };
            gen_cipher_preset(&pt->cipher, 0);
            pt->jukebox = (q_jukebox){ 0, 36, 64, 0, 2, 0, 36 };
            pt->mimic = (q_mimic){ 0, 1, 16, 0, 0, { { 0 } } };   /* no phrase: silent until LISTEN */
            pt->tonnetz = (q_tonnetz){ 48, 3, 2, 0, 1, 0, 1, 1, (uint16_t)(TZ_R | TZ_L << 2 | TZ_R << 4 | TZ_L << 6) };
            pt->chords = (q_chords){ 48, 4, 2, 0, 1, { CH_MAKE(0, CS_TRIAD), CH_MAKE(5, CS_TRIAD), CH_MAKE(3, CS_TRIAD), CH_MAKE(4, CS_TRIAD) } };
            pt->lanes.note = 48;
            for (int l = 0; l < L_N; l++) {
                lanes_set_len(&pt->lanes, l, LANES_LEN[l]);
                for (int c = 0; c < 16; c++) lanes_set(&pt->lanes, l, c, LANES_V[l][c]);
            }
            for (int k = 0; k < Q_STEPS; k++) {
                q_step *st = &pt->steps[k];
                st->note[0] = 60; st->vel = 100; st->len = 4; st->prob = 20;
            }
        }
    }
}

int lock_find(const q_pattern *pt, int step, int param)
{
    for (int i = 0; i < pt->nlocks; i++)
        if (pt->locks[i].step == step && pt->locks[i].param == param) return i;
    return -1;
}

/* The render reads nlocks and the entries concurrently: an entry is complete before nlocks counts it. */
int lock_set(q_pattern *pt, int step, int param, int value)
{
    int i = lock_find(pt, step, param);
    if (i >= 0) { pt->locks[i].value = (uint8_t)value; return 0; }
    if (pt->nlocks >= Q_LOCKS) return -1;
    pt->locks[pt->nlocks] = (q_lock){ (uint8_t)step, (uint8_t)param, (uint8_t)value };
    __atomic_thread_fence(__ATOMIC_RELEASE);
    pt->nlocks++;
    return 0;
}

void lock_del(q_pattern *pt, int step, int param)
{
    int i = lock_find(pt, step, param);
    if (i < 0) return;
    pt->locks[i] = pt->locks[pt->nlocks - 1];
    __atomic_thread_fence(__ATOMIC_RELEASE);
    pt->nlocks--;
}

/* Swap the last entry in, then shrink: the render may read a lock twice for a moment, never half of one (lock_del
   likewise). */
void lock_clear_step(q_pattern *pt, int step)
{
    for (int i = 0; i < pt->nlocks;) {
        if (pt->locks[i].step != step) { i++; continue; }
        pt->locks[i] = pt->locks[pt->nlocks - 1];
        __atomic_thread_fence(__ATOMIC_RELEASE);
        pt->nlocks--;
    }
}

/* frames per step = 750000/17 Hz x 60 / tempo x beats = 45000000 x beats_num / (17 x tempo x beats_den) */
void seq_step_ratio(int tempo, int div, uint32_t *num, uint32_t *den)
{
    static const uint8_t bnum[DIV_N] = { 1, 1, 1, 1, 1, 2, 1, 2, 4 }, bden[DIV_N] = { 8, 6, 4, 3, 2, 3, 1, 1, 1 };
    *num = 45000000u * bnum[div];
    *den = 17u * (uint32_t)tempo * bden[div];
}

/* The step at c keeps its start: carry the fractional start into the new denominator, rounded up like a start
   frame (r * den' < 2^32 for tempo <= 240). */
static void clock_set(q_clock *c, int tempo, int div)
{
    uint32_t num, den;
    if (tempo == c->tempo && div == c->div) return;
    seq_step_ratio(tempo, div, &num, &den);
    if (c->den) {
        uint32_t r = c->next_r * den;
        c->next_r = r / c->den + (r % c->den > 0);
    }
    c->tempo = tempo;
    c->div = div;
    c->num = num;
    c->den = den;
}

static void clock_next(q_clock *c)
{
    c->next_r += c->num;
    c->next_i += c->next_r / c->den;
    c->next_r %= c->den;
}

/* Out of line: inlined 64-bit multiplies among 16-bit loads now and then corrupt a register (base/bsp/docs/CPU.md) */
static __attribute__((noinline)) int64_t mul64(int64_t a, int64_t b) { return a * b; }

/* ceil(c's start + spf x f / 4800) in frames: f in 4800ths of a step keeps micro (200 per 24th), swing (96 per %)
   and ratchets (4800 / r) whole */
static int64_t date(const q_clock *c, int64_t f)
{
    int64_t x = mul64(c->next_r, 4800) + mul64(c->num, f), d = mul64(4800, c->den);
    return (int64_t)c->next_i + (x >= 0 ? (x + d - 1) / d : -(-x / d));
}

/* the step at c is planned half a step ahead (whole: a step ahead): its start minus half a step falls before end. A
   MARBLES step is planned a whole step ahead, so that its scene's marble falls for a step before the note sounds */
static int due(const q_clock *c, uint64_t end, int whole)
{
    return mul64((int64_t)c->next_i - (int64_t)end, 2 * (int64_t)c->den) + 2 * (int64_t)c->next_r < (int64_t)c->num << whole;
}

/* a's start <= b's, exactly */
static int not_after(const q_clock *a, const q_clock *b)
{
    return mul64(mul64((int64_t)a->next_i - (int64_t)b->next_i, a->den), b->den) + mul64(a->next_r, b->den)
        <= mul64(b->next_r, a->den);
}

static void queue_push(q_queue *q, uint64_t at, uint32_t gate, q_event e)
{
    int i = q->n++;
    for (; i > 0 && (q->e[i - 1].at > at || (q->e[i - 1].at == at && q->e[i - 1].e.on > e.on)); i--)
        q->e[i] = q->e[i - 1];
    q->e[i] = (q_queued){ at, gate, e };
}

static q_queued queue_take(q_queue *q, int i)
{
    q_queued e = q->e[i];
    for (q->n--; i < q->n; i++) q->e[i] = q->e[i + 1];
    return e;
}

/* A queued note-on also holds a place for its note-off: n + ons never passes SEQ_QUEUE, so a note-off always
   finds room and a note-on that would not is dropped (0). */
static int queue_push_on(q_queue *q, uint64_t at, uint32_t gate, q_event e)
{
    if (q->n + q->ons + 2 > SEQ_QUEUE) return 0;
    queue_push(q, at, gate, e);
    q->ons++;
    return 1;
}

#define TIED UINT32_MAX     /* q_queued.gate of a tied note-on */
#define HELD UINT64_MAX     /* q_queued.at of a tied note's note-off: it leaves at a legato, an untie or seq_stop */

/* the pending tie's note-on if still queued, -1 if it has begun: ties leave in the order planned, so the last */
static int tied_on(const q_queue *q)
{
    int t = -1;
    for (int i = 0; i < q->n; i++)
        if (q->e[i].e.on && q->e[i].gate == TIED) t = i;
    return t;
}

/* the date of the last queued tied or legato note-on, 0 none */
static int64_t tie_date(const q_queue *q)
{
    int64_t d = 0;
    for (int i = 0; i < q->n; i++)
        if (q->e[i].e.on && (q->e[i].gate == TIED || (q->e[i].e.flags & EV_LEGATO))) d = (int64_t)q->e[i].at;
    return d;
}

/* the step at the track's x plays no note to replace the tied one: that one ends at the step's grid start */
static void untie(q_seq *s, int t)
{
    q_queue *q = &s->q[t];
    int64_t at = date(&s->t[t].x, 0);
    int i = tied_on(q);
    s->t[t].tie = 0;
    if (i >= 0) {
        q->e[i].gate = at > (int64_t)q->e[i].at ? (uint32_t)(at - (int64_t)q->e[i].at) : 0;
        return;
    }
    for (i = 0; q->e[i].at != HELD; i++) {}
    queue_push(q, (uint64_t)at, 0, queue_take(q, i).e);
}

/* A scene starts the track over at bar b: step 0 of the scene's pattern, both clocks at b. The note-ons queued for b
   or later go (their note-offs are not queued yet); a tie the kept note-ons leave pending ends at b, unless a kept
   legato note-on ends it, so no later step looks for a held note-off that is gone. */
static void reanchor(q_seq *s, const q_project *p, int t, const q_clock *b)
{
    const q_scene *sc = &p->scene[s->launch];
    q_seq_track *tr = &s->t[t];
    q_queue *q = &s->q[t];
    uint64_t at = (uint64_t)date(b, 0);
    int tied = -1, legato = -1, held = -1;
    for (int i = 0; i < q->n;) {
        const q_queued *e = &q->e[i];
        if (e->e.on && e->at >= at) {
            queue_take(q, i);
            q->ons--;
            continue;
        }
        if (e->e.on && e->gate == TIED) tied = i;
        if (e->e.on && (e->e.flags & EV_LEGATO)) legato = i;
        if (e->at == HELD) held = i;
        i++;
    }
    if (tied >= 0 && tied >= legato) q->e[tied].gate = (uint32_t)(at - q->e[tied].at);
    else if (legato < 0 && held >= 0) queue_push(q, at, 0, queue_take(q, held).e);
    if (tr->planned) {                  /* that step does not begin */
        tr->h[1] = tr->h[0];
        tr->h[0].step = -1;
    }
    tr->x = *b;
    tr->pos = 0;
    tr->planned = tr->loops = tr->tie = tr->anchor = tr->jump = 0;
    tr->drift = tr->rest = tr->jmp = 0;
    tr->k = tr->row = -1;
    if (sc->pat[t] != tr->pat)
        __builtin_memset(s->pass[t], 0, sizeof s->pass[t]);
    tr->pat = tr->want = sc->pat[t];
    tr->path = p->pat[t][tr->pat].path;
    gen_reset(&s->g[t], &s->rng);
    s->mute = (s->mute & ~(1 << t)) | (sc->mute & 1 << t);
}

/* a launch pending: entry its song entry (-1 by hand), bar -1 the next bar, fixed at the next block */
static void pend(q_seq *s, int scene, int entry, int bar)
{
    s->launch = scene;
    s->lentry = entry;
    s->bar = bar;
    for (int t = 0; t < Q_TRACKS; t++) s->t[t].anchor = 1;
}

void seq_start(q_seq *s, const q_project *p, int count_in)
{
    uint64_t now = s->now;
    q_clock a = { now, 0, 0, 0, 0, 0 };
    uint32_t gcount[Q_TRACKS], pr_w = s->pr_w;   /* the readers keep their place in the notes and PRINT's steps */
    uint16_t padmute[Q_TRACKS];
    __builtin_memcpy(gcount, s->gcount, sizeof gcount);
    __builtin_memcpy(padmute, s->padmute, sizeof padmute);
    __builtin_memset(s, 0, sizeof *s);
    __builtin_memcpy(s->gcount, gcount, sizeof gcount);
    __builtin_memcpy(s->padmute, padmute, sizeof padmute);
    s->pr_w = pr_w;
    s->now = now;
    s->running = 1;
    s->rng = (uint32_t)now | 1;         /* xorshift: never 0 */
    s->count = 4 * count_in;
    s->beat = a;
    s->mute = s->seen_mute = p->mute;
    s->launch = s->entry = -1;
    clock_set(&a, p->tempo, DIV_1);     /* a bar's den divides every div's: the anchor carries exactly */
    if (count_in) clock_next(&a);
    for (int t = 0; t < Q_TRACKS; t++) {
        q_seq_track *tr = &s->t[t];
        tr->x = a;
        tr->k = tr->row = -1;
        tr->pat = tr->want = tr->seen = p->pattern[t];
        tr->path = p->pat[t][tr->pat].path;
        tr->h[0].step = tr->h[1].step = -1;
        gen_reset(&s->g[t], &s->rng);
    }
    if (p->song_on && p->nsong) pend(s, p->song[0].scene, 0, count_in);
}

void seq_click(q_seq *s, int on) { s->click = on; }

void seq_launch(q_seq *s, int scene) { pend(s, scene, -1, -1); }

void seq_print(q_seq *s, int track, int pat)
{
    s->print_pat = pat;
    s->printing = 0;
    s->print = track + 1;
}

int seq_printed(const q_seq *s, uint32_t *seen, q_print *out)
{
    uint32_t w = s->pr_w;
    if (*seen == w)
        return 0;
    if (w - *seen > SEQ_PRINT)
        *seen = w - SEQ_PRINT;
    __asm__ volatile("" ::: "memory");   /* the step after its index */
    *out = s->pr[*seen % SEQ_PRINT];
    ++*seen;
    return 1;
}

void seq_jump(q_seq *s, int track, int pat)
{
    s->t[track].want = pat;
    s->t[track].jump = 1;
}

int seq_scene_started(q_seq *s)
{
    int n = s->started - 1;
    s->started = 0;
    return n;
}

int seq_song_entry(const q_seq *s) { return s->running ? s->entry : -1; }

void seq_stop(q_seq *s, q_event *out, int *n)
{
    *n = 0;
    for (int t = 0; t <= Q_TRACKS; t++) {
        for (int i = 0; i < s->q[t].n; i++)
            if (!s->q[t].e[i].e.on) {
                out[*n] = s->q[t].e[i].e;
                out[(*n)++].offset = 0;
            }
        s->q[t].n = s->q[t].ons = 0;
    }
    s->running = 0;
}

/* the last step planned whose grid start the block's start has reached, 0 none */
static const q_planned *current(const q_seq *s, int track)
{
    const q_seq_track *tr = &s->t[track];
    if (!s->running || tr->h[1].step < 0) return 0;
    if ((int64_t)s->now >= date(&tr->h[1].c, 0)) return &tr->h[1];
    return tr->h[0].step < 0 ? 0 : &tr->h[0];
}

float seq_bar_frames(const q_seq *s)
{
    if (!s->running) return -1.0f;
    if (!s->beat.den) return s->count ? -1.0f : 0.0f;   /* before the first block: its first beat starts now */
    int64_t next = date(&s->beat, 0);
    int beat = next > (int64_t)s->now ? s->beats - 1 : s->beats;   /* the beat in progress */
    if (beat < s->count) return -1.0f;
    float fpb = (float)s->beat.num / (float)s->beat.den;
    float in = next > (int64_t)s->now ? fpb - (float)(next - (int64_t)s->now) : 0.0f;
    return (float)(beat % 4) * fpb + (in > 0.0f ? in : 0.0f);
}

int seq_pos(const q_seq *s, int track)
{
    const q_planned *c = current(s, track);
    return c ? c->step : -1;
}

int seq_pattern(const q_seq *s, int track)
{
    const q_planned *c = current(s, track);
    return c ? c->pat : s->t[track].pat;
}

static int64_t swung(const q_planned *h, const q_project *p)
{
    return date(&h->c, h->rank & 1 ? 96 * (p->swing - 50) : 0);
}

/* The next step is planned before the block's start passes halfway to it, except exactly halfway between two
   unswung starts: that one block gets the current step at micro 11. The first step is planned during the count-in:
   its last half step gives that step. */
int seq_locate(const q_seq *s, const q_project *p, int track, int *micro, int *pat)
{
    const q_seq_track *tr = &s->t[track];
    const q_planned *c = current(s, track);
    int64_t now = (int64_t)s->now;
    if (!c && s->running && tr->h[1].step >= 0) c = &tr->h[1];   /* the count-in's end: the first step, planned */
    if (!c) return -1;
    if (c == &tr->h[0] && now - swung(c, p) >= swung(&tr->h[1], p) - now) c = &tr->h[1];
    int64_t d = mul64(mul64(now - swung(c, p), 24), c->c.den), num = c->c.num;
    int m = (int)((2 * d + (d < 0 ? -num : num)) / (2 * num));
    if (m < -12) return -1;             /* still in the count-in, more than half a step before the first step */
    *micro = m < -11 ? -11 : m > 11 ? 11 : m;
    *pat = c->pat;
    return c->step;
}

int seq_quantize(int micro, int quant) { return quant == 0 ? micro : quant == 1 ? micro / 2 : 0; }

static const uint8_t PATHS[4][16] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
    { 0, 1, 2, 3, 7, 6, 5, 4, 8, 9, 10, 11, 15, 14, 13, 12 },      /* SNAKE */
    { 0, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15 },      /* COLUMNS */
    { 0, 1, 2, 3, 7, 11, 15, 14, 13, 12, 8, 4, 5, 6, 10, 9 },      /* SPIRAL */
};

static const uint8_t DIV96[DIV_N] = { 3, 4, 6, 8, 12, 16, 24, 48, 96 };   /* a step of each DIV_*, in 96ths of a bar */

static uint32_t seq_rand(q_seq *s)
{
    s->rng ^= s->rng << 13;
    s->rng ^= s->rng >> 17;
    s->rng ^= s->rng << 5;
    return s->rng;
}

/* a pass of the pattern, in steps */
static int loop_len(const q_seq_track *tr, const q_pattern *pt, int src)
{
    if (src != SRC_STEP) return gen_loop(pt);
    return tr->path == PATH_XY ? pt->xlen : pt->len;
}

/* a mod b, in 0..b-1 */
static int imod(int64_t a, int b) { int r = (int)(a % b); return r < 0 ? r + b : r; }

/* the step the track's rank plays; n: its steps since the anchor */
static int step_at(q_seq *s, q_seq_track *tr, const q_pattern *pt, uint32_t n)
{
    int len = pt->len, k = tr->k, m = 0;
    switch (tr->path) {
    case PATH_XY: return 4 * tr->row + k;
    case PATH_REV: k = len - 1 - k; break;
    case PATH_PINGPONG:
        k = len > 1 ? imod((int64_t)n - tr->drift, 2 * len - 2) : 0;
        if (k >= len) k = 2 * len - 2 - k;
        break;
    case PATH_RANDOM: k = (int)(seq_rand(s) % (uint32_t)len); break;
    case PATH_SNAKE: m = 1; break;
    case PATH_COLUMNS: m = 2; break;
    case PATH_SPIRAL: m = 3; break;
    }
    return 16 * (k / 16) + PATHS[m][k % 16];
}

/* The step's condition, then its probability: whether it plays. A step with a condition of its own or a
   probability sets PRE. */
static int decide(q_seq *s, q_seq_track *tr, const q_step *st)
{
    int c = st->cond, a = c & 15, b = c >> 4, own = 1, ok;
    if (c == CD_PRE || c == CD_NPRE) {
        ok = tr->pre == (c == CD_PRE);
        own = 0;
    } else if (c == CD_FIRST || c == CD_NFIRST) {
        ok = (tr->loops == 0) == (c == CD_FIRST);
    } else if (c == CD_FILL || c == CD_NFILL) {
        ok = s->fill == (c == CD_FILL);
    } else if (b >= 2 && b <= 8 && a >= 1 && a <= b) {
        ok = tr->loops % b == a - 1;
    } else {                            /* NONE, or a byte out of range: no condition */
        ok = 1;
        own = st->prob < 20;
    }
    if (ok && st->prob < 20) ok = st->prob && seq_rand(s) % 20 < st->prob;
    if (own) tr->pre = ok;
    return ok;
}

/* the note the live transposition makes of a step's note: semitones, or degrees of the project's scale (FLEET: of its
   allowed notes; a note out of them counts from where it is); a KIT's pads stay */
static int transposed(const q_seq *s, const q_project *p, int t, int note)
{
    int d = s->transpose;
    if (!d || p->sound[t].model == M_KIT)
        return note;
    const q_pattern *pt = &p->pat[t][s->t[t].pat];   /* FLEET: in its own notes, as KEYS plays them */
    note = s->tdeg ? gen_degrees(note, pt->src == SRC_MARBLES ? gen_allowed(p, pt) : gen_scale(p), d) : note + d;
    return note < 1 ? 1 : note > 127 ? 127 : note;
}

/* a PITCH lock of the step, 0 OFF (out of range too) */
static int pitch_lock(const q_pattern *pt, int step, int param)
{
    int i = lock_find(pt, step, param), v = i < 0 ? 0 : pt->locks[i].value;
    return v > SF_MAX(param) ? 0 : v;
}

/* the note TONALITY v makes of note, in the scale sc */
static int tonal(q_seq *s, int note, int v, uint16_t sc)
{
    switch (v) {
    case T_OCT: note += 12; break;
    case T_5TH: return gen_degrees(note, sc, 4);
    case T_3RD: return gen_degrees(note, sc, 2);
    case T_UP: note++; break;
    case T_DOWN: note--; break;
    case T_SNAP33:
    case T_SNAP66:
    case T_SNAP100:                     /* to the nearest note of the scale, down on a tie, so many hits in 100 */
        if (!(sc >> note % 12 & 1) && (v == T_SNAP100 || (int)(seq_rand(s) % 100u) < (v == T_SNAP33 ? 33 : 66)))
            for (int d = 1; d < 12; d++) {
                if (sc >> (note - d + 120) % 12 & 1) { note -= d; break; }
                if (sc >> (note + d) % 12 & 1) { note += d; break; }
            }
        break;
    }
    return note < 1 ? 1 : note > 127 ? 127 : note;
}

/* A tie pending from the step before: the first note-on queued is its legato. A slide ties the first note of the
   last repetition. A legato or tied note-on comes no earlier than the last one queued, so they leave the queue in
   the order planned (micro-timing can otherwise put a step's notes before the step before's) and a legato removes
   the note-off of the note it replaces. acc: the accented note slots (bit i: note[i]), on top of SF_ACCENT's all; bit
   4 + i: note[i] a ghost note, at velocity acc >> 8 (ATLAS's GHOST). */
static void plan_notes(q_seq *s, const q_project *p, int t, const q_step *st, int step, int acc, int gen)
{
    q_seq_track *tr = &s->t[t];
    q_queue *q = &s->q[t];
    int r = STEP_RATCHET(st), g = r > 1 && st->len > 8 ? 8 : st->len, hold = 0;
    int64_t f = 200 * st->micro + (tr->ak & 1 ? 96 * (p->swing - 50) : 0), from = tie_date(q);
    int strum = STRUM_TICKS[SF_STRUM(st)];     /* the notes one after the other (a STEP's: printed or recorded) */
    const q_pattern *pt = &p->pat[t][tr->pat];
    int pv[4] = { 0, 0, 0, 0 }, pitch = !gen && p->sound[t].model != M_KIT && !(tr->spk & 2);   /* PITCH: RAMP UP, RAMP DOWN, RANDOM, TONALITY */
    uint16_t sc = gen_scale(p);
    if (pitch)
        for (int k = 0; k < 4; k++) pv[k] = pitch_lock(pt, step, LK_RAMPU + k);
    if (st->flags & SF_ACCENT) acc |= 15;
    for (int j = 0; j < r; j++) {
        int deg = 0;                    /* this hit's place on its ramps, in degrees of the scale */
        if (pitch) {
            int h = s->hits[t][step];
            s->hits[t][step] = (uint8_t)((h + 1) % 60);   /* (60: every ramp's length divides it) */
            for (int k = 0; k < 3; k++)
                if (pv[k]) {
                    int n = 2 + (pv[k] - 1) % 5, oct = pv[k] <= 5 ? 1 : 3, x = k == 2 ? (int)(seq_rand(s) % (uint32_t)n) : h % n;
                    int off = (2 * x * oct * __builtin_popcount(sc) + n - 1) / (2 * (n - 1));
                    deg += k == 1 ? -off : off;
                }
        }
        for (int i = 0; i < 4; i++) {
            int64_t on = date(&tr->x, f + 4800 * j / r + strum * i), off = date(&tr->x, f + 4800 * j / r + 600 * g / r + strum * i);
            if (tr->hl && !gen && j == r - 1)   /* HOLD: the last hit held to its end, whatever RATCHET */
                off = date(&tr->x, f + 4800 * tr->hl + strum * i);
            if (on < (int64_t)s->now) on = (int64_t)s->now;     /* dated before this block: at its start */
            if (!st->note[i]) continue;
            if (p->sound[t].model == M_KIT && s->padmute[t] >> ((st->note[i] - KIT_NOTE) & 15) & 1) continue;   /* PAD MUTES */
            int note = st->note[i];
            if (pitch) {
                note = gen_degrees(note, sc, deg);
                if (pv[3] && pv[3] != T_IGNORE) note = tonal(s, note, pv[3], sc);
            }
            if (pv[3] != T_IGNORE) note = transposed(s, p, t, note);
            int vel = acc >> (4 + i) & 1 ? acc >> 8 : acc >> i & 1 ? st->vel + 32 : st->vel;
            if (vel > 127) vel = 127;
            int tie = (st->flags & SF_SLIDE) && j == r - 1 && !hold;
            int64_t a = (tr->tie || tie) && on < from ? from : on;
            if (j == 0 && p->pat[t][tr->pat].src != SRC_STEP) {      /* a generator's: for its scene, with its frame */
                uint32_t c = s->gcount[t] % 16u;
                s->gnote[t][c] = (uint8_t)note;
                s->gat[t][c] = (uint32_t)a;
                s->gcount[t]++;
            }
            uint32_t gate = tie ? TIED : off > a ? (uint32_t)(off - a) : 0, g64 = tie ? 0 : (gate + 63) / 64;   /* (a gate under 64 frames: 1, not unknown) */
            if (queue_push_on(q, (uint64_t)a, gate,
                    (q_event){ 0, (uint8_t)t, (uint8_t)note, (uint8_t)vel, 1, (uint8_t)tr->pat, (uint8_t)step,
                               (uint8_t)((tr->tie ? EV_LEGATO : 0) | (acc >> i & 1 ? EV_ACCENT : 0) | (j ? EV_REPEAT : 0) |
                                         (tr->spk & 1 ? EV_NOLOCK : 0) | (tr->spk & 2 ? EV_NOFUNC : 0) |
                                         (acc >> (4 + i) & 1 ? EV_GHOST : 0)), 0,
                               (uint16_t)g64 })) {   /* (at most 10 steps of a bar at 40 BPM: 41 360) */
                tr->tie = 0;
                hold |= tie;
            }
        }
        if (tr->tie) untie(s, t);       /* no note-on to replace it: before this step ties one of its own */
    }
    tr->tie = hold;
}

/* Plans the track's steps due before end. A step's duration is fixed when it begins (its start falls in a block),
   as in a plain grid: a tempo change while it is only planned reaches it. b: the bar a scene starts at, 0 none; the
   track starts over there once its next step would start at b or later.
   The rank in the pass is the steps since the anchor (PLAY, a scene) modulo the loop's length, as after a STOP and a
   PLAY: a length changed and back keeps the track on the others, two lengths make a polyrhythm from the anchor. A pass
   ends when the rank does not move on: the pattern asked is taken then (at once after seq_jump). */
/* the track's next step starts a pass (or jumps): it takes the pattern asked */
static int wraps(const q_seq_track *tr, const q_pattern *pt, int src)
{
    if (tr->jump) return 1;
    if (tr->k < 0) return 0;
    uint32_t n = tr->pos / DIV96[pt->div];
    int len = loop_len(tr, pt, src);
    if (tr->want != tr->pat)            /* a pattern asked: at the loop's end on the grid, the drift aside */
        return (int)(n % (uint32_t)len) <= tr->ak;
    return !tr->rest && !tr->jmp && imod((int64_t)n - tr->drift, len) <= tr->k;   /* a stay or a jump is no new loop */
}

/* the place in the play order a JUMP goes to from place k, in a pass of m places (PINGPONG: there and back) over len
   steps: the steps it names are counted in len, on the way there; -1: ALIGN. *fwd: it moved on, not back */
static int jump_rank(q_seq *s, int j, int k, int m, int len, int *fwd)
{
    *fwd = j != J_BACK && j != J_STAY && j != J_ALIGN;
    switch (j) {
    case J_START: return 0;
    case J_S5: return 4 % len;
    case J_S9: return 8 % len;
    case J_S13: return 12 % len;
    case J_FWD: return (k + 2) % m;
    case J_BACK: return imod(k - 1, m);
    case J_FB:
        if (seq_rand(s) & 1) return (k + 2) % m;
        *fwd = 0;
        return imod(k - 1, m);
    case J_STAY: return k;
    case J_RND: return (int)(seq_rand(s) % (uint32_t)len);
    default: return -1;
    }
}

/* a SPARK lock of the step: 1 if what it gates plays on pass c (from 0): OFF always, 1..8 the first of every 2..9,
   RND one in two */
static int spark(q_seq *s, const q_pattern *pt, int step, int param, int c)
{
    int i = lock_find(pt, step, param), v = i < 0 ? 0 : pt->locks[i].value;
    if (!v || v > SPARK_RND)
        return 1;
    return v == SPARK_RND ? (int)(seq_rand(s) & 1u) : c % (v + 1) == 0;
}

/* a RHYTHM lock of the step: 0 OFF; RND drawn 1-9 */
static int rh_lock(q_seq *s, const q_pattern *pt, int step, int param)
{
    int i = lock_find(pt, step, param), v = i < 0 ? 0 : pt->locks[i].value;
    if (v > (param == LK_JUMP ? J_RND : RH_RND))   /* out of range (a damaged flash; another lock swapped in by lock_del): OFF */
        return 0;
    return v == RH_RND && param != LK_JUMP ? 1 + (int)(seq_rand(s) % 9u) : v;
}

static void plan(q_seq *s, const q_project *p, int t, uint64_t end, const q_clock *b)
{
    q_seq_track *tr = &s->t[t];
    for (;;) {
        if (b && tr->anchor && not_after(b, &tr->x)) reanchor(s, p, t, b);
        const q_pattern *pt = &p->pat[t][tr->pat];
        int src = pt->src;              /* read once: the loop length and the step come from one source */
        int wrap = !tr->planned && wraps(tr, pt, src);
        if (wrap) {
            pt = &p->pat[t][tr->want];
            src = pt->src;
        }
        clock_set(&tr->x, p->tempo, pt->div);
        if (tr->planned) {
            if (date(&tr->x, 0) >= (int64_t)end) return;
            clock_next(&tr->x);
            tr->planned = 0;
            continue;
        }
        if (!due(&tr->x, end, src == SRC_MARBLES)) return;
        if (wrap) {                     /* the pattern and its path are taken at the wrap */
            if (tr->want != tr->pat) {   /* (a new pattern: reset once; JUKEBOX's bars still count from PLAY) */
                uint32_t jn = s->g[t].juke_n;
                gen_reset(&s->g[t], &s->rng), tr->src = src + 1;
                s->g[t].juke_n = jn;
            }
            if (tr->want != tr->pat) {  /* the drift goes with the pattern; SPARK counts the new one's passes */
                tr->drift = tr->rest = tr->jmp = 0;
                __builtin_memset(s->pass[t], 0, sizeof s->pass[t]);
            }
            tr->loops = tr->want != tr->pat ? 0 : tr->loops + 1;
            tr->pat = tr->want;
            tr->path = pt->path;
            tr->jump = 0;
        }
        uint32_t n = tr->pos / DIV96[pt->div];
        int len = loop_len(tr, pt, src), stay = 0;
        if (src != SRC_STEP)            /* a generator: no RHYTHM, in line */
            tr->drift = tr->rest = tr->jmp = 0;
        if (tr->rest) {                 /* PULSE, HOLD: the same step again, the track one step behind */
            tr->rest--;
            tr->ri++;
            tr->drift++;
            stay = 1;
        } else if (tr->jmp) {
            int m = tr->path == PATH_PINGPONG && len > 1 ? 2 * len - 2 : len, fwd;   /* the places of a pass */
            int k = imod((int64_t)n - 1 - tr->drift, m), r = jump_rank(s, tr->jmp, k, m, len, &fwd);
            if (fwd && r >= 0 && r <= k)  /* on over the loop's end: a new loop (COND) */
                tr->loops++;
            tr->drift = r < 0 ? 0 : (int32_t)((int64_t)n - r);
            tr->jmp = 0;
        }
        tr->ak = (int)(n % (uint32_t)len);
        tr->k = src == SRC_STEP ? imod((int64_t)n - tr->drift, len) : tr->ak;
        /* XY's rows run on the bar from the anchor, so a tempo change keeps them on the X steps: every division is a
           whole number of 96ths of a bar. A row starting with the X step applies to it */
        tr->row = (int)(tr->pos / DIV96[pt->ydiv] % pt->ylen);
        tr->pos += DIV96[pt->div];
        int gen = src != SRC_STEP, step = gen ? tr->k : stay ? tr->h[1].step : step_at(s, tr, pt, n), acc = 0;   /* (RANDOM,
                                                                     XY: a repeat is the step again, not a new pick) */
        tr->h[0] = tr->h[1];
        tr->h[1] = (q_planned){ step, tr->pat, tr->ak, tr->x };    /* rank: the grid's, which the swing follows */
        /* a muted step still decides: it counts for PRE (and draws its probability); a generator still computes its
           step, so its state moves on. A generator's step has no condition nor probability. */
        q_step g;
        const q_step *st = &g;
        if (tr->src && tr->src != src + 1)   /* SOURCE changed while playing: the generator starts over (CHORDS, TONNETZ line up) */
            gen_reset(&s->g[t], &s->rng);
        tr->src = src + 1;
        s->g[t].fill = s->fill;           /* JUKEBOX plays its fill while FILL is held */
        if (gen) acc = gen_step(&s->g[t], p, t, pt, tr->k, &s->rng, &g);
        else st = &pt->steps[step];
        int kit = p->sound[t].model == M_KIT, lead = pt->follow - 1;
        if (lead >= 0 && !kit && s->froot[lead] && p->sound[lead].model != M_KIT && (st->flags & SF_ON)) {   /* FOLLOW: the leader's root, in this octave */
            int lo = 0, a = 0, gh = 1;
            for (int i = 0; i < 4; i++)
                if (st->note[i]) {
                    if (!lo || st->note[i] < lo) lo = st->note[i];
                    a |= acc >> i & 1;
                    gh &= acc >> (4 + i) & 1;
                }
            if (lo) {
                int r = s->froot[lead] % 12 + lo / 12 * 12;
                if (st != &g) g = *st, st = &g;
                g.note[0] = (uint8_t)(r > 127 ? r - 12 : r);
                g.note[1] = g.note[2] = g.note[3] = 0;
                acc = (acc & ~0xFF) | a | gh << 4;
            }
        }
        if (gen && s->print == t + 1 && tr->pat == s->print_pat && (s->printing || tr->k == 0)) {   /* PRINT, from rank 0 */
            q_print *r = &s->pr[s->pr_w % SEQ_PRINT];
            r->st = g;
            if (acc & 15) r->st.flags |= SF_ACCENT;
            if (acc & 0xF0 && g.note[1]) {      /* ghosts beside a part: left out (the step has one VEL) */
                int m = acc >> 4 & 15, k = 0;
                for (int j = 0; j < 4; j++)
                    if (g.note[j] && !(m >> j & 1)) r->st.note[k++] = g.note[j];
                if (k)                          /* (all ghosts: kept, at their VEL) */
                    while (k < 4) r->st.note[k++] = 0;
                else
                    r->st.note[0] = g.note[0], r->st.note[1] = g.note[1], r->st.note[2] = g.note[2], r->st.note[3] = g.note[3];
            }
            r->k = (uint8_t)tr->k;
            r->n = (uint8_t)len;
            __asm__ volatile("" ::: "memory");   /* the step before its index */
            s->pr_w++;
            s->printing = tr->k + 1 < len;
            if (!s->printing) s->print = 0;
        }
        int hold = 0;
        if (!gen && !stay) {            /* the step entered: its SPARK, then its RHYTHM functions */
            int c = s->pass[t][step];
            s->pass[t][step] = (uint16_t)((c + 1) % 2520);
            tr->spk = (uint8_t)(!spark(s, pt, step, LK_SPARKP, c) | !spark(s, pt, step, LK_SPARKC, c) << 1);
        } else if (gen) {
            tr->spk = 0;
        }
        if (!gen && !stay && !(tr->spk & 2)) {
            int pu = rh_lock(s, pt, step, LK_PULSE);
            hold = rh_lock(s, pt, step, LK_HOLD);
            int total = pu + 1 > hold ? pu + 1 : hold;
            tr->rest = (uint8_t)(total - 1);
            tr->hl = (uint8_t)hold;
            tr->ri = 0;
            tr->jmp = (uint8_t)rh_lock(s, pt, step, LK_JUMP);
        } else if (!gen && !stay) {     /* FUNC skipped: none this pass */
            tr->rest = tr->hl = tr->ri = tr->jmp = 0;
        } else if (stay) {
            hold = tr->hl;
        }
        if (hold && (st->flags & SF_ON)) {     /* one attack held HOLD steps */
            if (st != &g) g = *st, st = &g;
            g.len = (uint8_t)(8 * hold);
        }
        int attack = !stay || tr->ri % (tr->hl ? tr->hl : 1) == 0;
        int on = (st->flags & SF_ON) && (gen || (stay ? tr->ron : decide(s, tr, st)));
        tr->ron = (uint8_t)on;
        if (!attack) {                  /* held: nothing new */
            tr->planned = 1;
            continue;
        }
        if (on && !kit) {                   /* what FOLLOW reads, muted or not */
            int q, r = gen_chord_root(st->note, 4, &q);
            if (r > 0) s->froot[t] = (uint8_t)r, s->fqual[t] = (int8_t)q;
        }
        if (on && !(s->mute >> t & 1))
            plan_notes(s, p, t, st, step, acc, gen);
        else if (tr->tie) untie(s, t);
        tr->planned = 1;
    }
}

int seq_gen_notes(const q_seq *s, int track, uint32_t *seen, uint8_t *notes, uint32_t *at, int max)
{
    uint32_t end = s->gcount[track], k = *seen;
    int n = 0;
    if (end - k > 16u)                  /* too far behind: the ring holds the last 16 */
        k = end - 16u;
    for (; k != end && n < max; k++, n++) {
        notes[n] = s->gnote[track][k % 16u];
        at[n] = s->gat[track][k % 16u];
    }
    *seen = k;
    return n;
}

static void emit(q_event *out, int *n, uint64_t now, const q_queued *q)
{
    out[*n] = q->e;
    out[(*n)++].offset = (uint16_t)(q->at < now ? 0 : q->at - now);
}

int seq_block(q_seq *s, const q_project *p, uint32_t nframes, q_event *out, int max)
{
    int n = 0;
    uint64_t end = s->now + nframes;
    q_clock bar = s->beat;
    if (!s->running) return 0;

    for (int t = 0; t < Q_TRACKS; t++)
        if (p->pattern[t] != s->t[t].seen) s->t[t].want = s->t[t].seen = p->pattern[t];
    if (p->mute != s->seen_mute) s->mute = s->seen_mute = p->mute;
    clock_set(&s->beat, p->tempo, DIV_4);
    if (s->launch >= 0) {               /* the launch's bar: not before the tracks start */
        if (s->bar < 0) s->bar = (s->beats + 3) / 4 > s->count / 4 ? (s->beats + 3) / 4 : s->count / 4;
        uint64_t r = s->beat.next_r + (uint64_t)mul64(s->beat.num, (uint32_t)(4 * s->bar - s->beats));
        bar = s->beat;
        uint64_t q = r / bar.den;
        bar.next_i += q;
        bar.next_r = (uint32_t)r - (uint32_t)q * bar.den;      /* r % den in 32 bits: no 64-bit multiply */
    }
    for (int64_t b; (b = date(&s->beat, 0)) < (int64_t)end; s->beats++, clock_next(&s->beat))
        if (s->click || s->beats < s->count)
            queue_push_on(&s->q[Q_CLICK_TRACK], (uint64_t)b, 0,
                    (q_event){ 0, Q_CLICK_TRACK, (uint8_t)(s->beats % 4 == 0), 100, 1, 0, 0, 0, 0 });
    int depth[Q_TRACKS];                /* FOLLOW: the leaders planned first, so a step both play takes the new chord */
    for (int t = 0; t < Q_TRACKS; t++) {
        int x = t, d = 0, f;
        for (; d < 3; x = f - 1, d++) {     /* (the pattern its next step plays: the one asked at a wrap) */
            const q_seq_track *r = &s->t[x];
            const q_pattern *cur = &p->pat[x][r->pat];
            if (!(f = p->pat[x][r->want != r->pat && wraps(r, cur, cur->src) ? r->want : r->pat].follow)) break;
        }
        depth[t] = d;
    }
    for (int d = 0; d <= 3; d++)
        for (int t = 0; t < Q_TRACKS; t++)
            if (depth[t] == d) plan(s, p, t, end, s->launch >= 0 && p->scene[s->launch].used ? &bar : 0);
    /* the launch has begun (every track has started over): reported, then the song's next entry. An entry lasts
       reps x its longest pattern, in whole bars. */
    if (s->launch >= 0 && date(&bar, 0) < (int64_t)end) {
        static const uint8_t u[DIV_N] = { 3, 4, 6, 8, 12, 16, 24, 48, 96 };    /* 24ths of a beat a step */
        const q_scene *sc = &p->scene[s->launch];
        if (sc->used) s->started = s->launch + 1;
        s->entry = s->lentry;
        s->launch = -1;
        if (s->entry >= 0 && p->song_on && p->nsong) {
            int m = 0, e = (s->entry + 1) % p->nsong;
            for (int t = 0; t < Q_TRACKS; t++) {
                const q_pattern *pt = &p->pat[t][sc->pat[t]];
                int n = (pt->src == SRC_STEP ? pt->len : gen_loop(pt)) * u[pt->div];
                if (n > m) m = n;
            }
            pend(s, p->song[e].scene, e, s->bar + p->song[s->entry].reps * ((m + 95) / 96));
        } else {
            s->entry = -1;
        }
    }

    /* the queues' heads by date, the lower track first at a date */
    for (;;) {
        q_queue *q = 0;
        for (int t = 0; t <= Q_TRACKS; t++)
            if (s->q[t].n && s->q[t].e[0].at < end && (!q || s->q[t].e[0].at < q->e[0].at)) q = &s->q[t];
        if (!q) break;
        q_queued e = q->e[0];
        int off = -1;                   /* a later note-off of the same note comes just before the note-on */
        for (int i = 1; e.e.on && off < 0 && i < q->n; i++)
            if (!q->e[i].e.on && q->e[i].e.note == e.e.note && q->e[i].at != HELD) off = i;
        if (n + 1 + (off >= 0) > max) break;
        if (off >= 0) {
            q_queued o = queue_take(q, off);
            o.at = e.at;
            emit(out, &n, s->now, &o);
        }
        queue_take(q, 0);
        if (e.e.on && (e.e.flags & EV_LEGATO)) {   /* it replaces the tied note, which has begun: no note-off for
                                                      that one */
            int i = 0;
            while (q->e[i].at != HELD) i++;
            e.e.from = queue_take(q, i).e.note;
        }
        emit(out, &n, s->now, &e);
        if (e.e.on) {
            q->ons--;
            if (e.e.track != Q_CLICK_TRACK)
                queue_push(q, e.gate == TIED ? HELD : e.at + e.gate, 0,
                        (q_event){ 0, e.e.track, e.e.note, 0, 0, e.e.pat, e.e.step, 0, 0 });
        }
    }
    s->now = end;
    return n;
}
