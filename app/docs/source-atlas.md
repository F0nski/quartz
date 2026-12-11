# ATLAS

[← Manual](index.html#s9) · [All pages](index.html#pages)

ATLAS plays drums from a map of 25 drum rhythms of 32 steps, each with three parts: bass drum, snare and hi-hat. You
don't write the beat: you move around the map with X and Y, between the rhythms, and thin each part out or fill it in
with its density. It is the quickest way to a groove that keeps moving, on a KIT or on a single drum.

## Pages and knobs

| Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| ATLAS | DIV | VOICE, 1–3 | NOTE (a kit: PAD) | SOURCE |
| MAP | X, 0–127 | Y, 0–127 | CHAOS, 0–127 | LEN, 1–32 |
| DENS | DENS 1 | DENS 2 | DENS 3 | GHOST, 0–15 (a kit) |
| ACCENT (a kit) | ACC BD | ACC SN | ACC HH | FOLLOW, SN or HH |

The numbers below were counted in the simulator on a KIT, at 120 BPM with DIV 1/16, over two loops.

| Knob | At 0 | Middle | At 127 |
| --- | --- | --- | --- |
| DENS 1–3, each part's density | The part is silent | The rhythm as drawn on the map: with all three at 64, about 4 hits a second | Every step the part can fill: about 11 hits a second with all three |
| X, Y, the place on the map | Both at 0: one corner's rhythm | Between four rhythms, blended | Both at 127: the opposite corner's rhythm |
| CHAOS | The pattern repeats exactly | — | The densities shaken at each loop: about 50 % more hits, rolls and ghost notes come and go |
| LEN, the steps that loop | 1: the first step over and over | 16: a bar of 4/4 at DIV 1/16 | 32: the whole rhythm, two bars (the default) |

- On a synth track, only the part VOICE plays, at the note NOTE.
- Accented hits play at full velocity. On a kit, they may play another pad (ACCENT, below).

## The scene

![ATLAS: the parts' hits as piles of blocks on a plateau, the step playing in pink](img/source-atlas.png "ATLAS")

The 32 steps lie on a plateau; each part's hits are piled as blocks in its colour, the step playing in pink. X, Y and
the densities rebuild the piles as you turn them; CHAOS shakes them. The steps past LEN go dark and empty, and the
corner reads the steps that loop, `1-20` for LEN 20.

## On a kit

The three parts play, each on its own pad: VOICE picks a part and PAD the pad it plays (BD, SN, HH, P4 to P16; pads 1,
2 and 3 in a new pattern). Two parts on the same pad play it once.

![ATLAS on a kit: VOICE 2, the snare part, plays pad 7](img/source-atlas-kit.png "ATLAS on a kit")

### Accents and ghost notes

The map has only three parts; on a kit, two settings draw more pads out of it.

- **ACC BD, ACC SN, ACC HH**: a part's accented hits play this pad instead of its own (`SAME`: its own pad, the
  default; any pad but pad 1, whose place SAME takes). HH's accents on the open hat (P4 in a new kit) open the hats on the strong beats; SN's on the clap (P6)
  put a clap on the loud snares. An accented hit still plays at full velocity. On this page the corner reads the three
  accent pads, BD's first (`-` for SAME), and the accented blocks get a white top.
- **GHOST** (DENS page, K4) and **FOLLOW**: the part FOLLOW names (the snare or the hi-hat) also plays its near-hits,
  the steps that would sound with a little more density, softly on its own pad: the closer to its density, the louder
  (velocity 10 to 40, where a hit plays at 95). GHOST sets how far under the density they reach; 0 plays none, and a part at DENS 0 has none.
  They come and go with X, Y and CHAOS like the hits, and show as thin slabs under the stacks; a dot before a
  density line marks the part FOLLOW names, bright while GHOST is on. PRINT keeps a ghost note alone on its step, at
  its velocity, and leaves out one that shares a step with a part (a step has one VEL).

![ATLAS's ACCENT page: SN's accents on the clap, HH's on the open hat, ghost notes on the snare](img/source-atlas-accent.png "ACCENT")

## PRESET

PRESET steps through the 25 rhythms of the map, setting X and Y on them: the fastest way to audition the map, before
fine-tuning between two rhythms with X and Y.

## Recipes

| Effect | Settings |
| --- | --- |
| A kick alone | DENS 2 and DENS 3 at 0: only the bass drum part, about a hit every two beats at the map's centre |
| A busy, living groove | DENS 1–3 at 100, CHAOS 60: about 9 hits a second, never quite the same loop |
| An odd meter | LEN 20 for 5/4 at DIV 1/16, LEN 14 for 7/8: the map's first steps, cut where the bar ends |
| Shaker instead of hats | On a kit, VOICE 3, PAD P15 (the shaker in a new kit) |
| Open hats on the accents | On a kit, ACCENT page, ACC HH P4 |
| Ghost notes on the snare | On a kit, DENS page, GHOST 8; ACCENT page, FOLLOW SN |
| A slow half-time beat | DIV 1/8: the same map, twice as slow |

**Inspired by** [Grids](https://pichenettes.github.io/mutable-instruments-documentation/modules/grids/manual/) by
Mutable Instruments: QUARTZ runs Grids' drum map and its pattern generator. Grids' Euclidean mode and its own clock
are not there.

---

[FLEET →](source-fleet.html)
