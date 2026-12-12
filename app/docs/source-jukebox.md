# JUKEBOX

[← Manual](index.html#s9) · [All pages](index.html#pages)

JUKEBOX plays drum grooves written by hand: 14 styles, from house to electro, each with 8 grooves from the plainest
to the busiest and a fill. VARIATION moves through a style's grooves and blends two neighbours between them; DENSITY
thins or fills the groove, CHAOS changes a few hits each loop, FILL plays the style's break every few bars. On a kit,
every pad the groove uses plays; on a synth, one part of it.

## Pages and knobs

| Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| JUKEBOX | DIV | STYLE, by name | VARIATION, 0–127 | SOURCE |
| GROOVE | DENSITY, 0–127 | CHAOS, 0–127 | FILL: OFF, 2, 4, 8, 16 | — |
| PART (a synth only) | PART: KICK, SNARE, HAT, PERC | NOTE | — | — |

A groove is two bars of 1/16 steps: 32 steps, each hit a ghost, a hit or an accent. A new pattern starts on HOUSE,
groove 3, DENSITY 64, CHAOS 0, FILL 4.

| Knob | At its start | Middle | At its end |
| --- | --- | --- | --- |
| VARIATION | 0: groove 1, the plainest (kick, snare or clap, a hat) | 54: groove 4 | 127: groove 8, the busiest, with percussion and ghosts |
| DENSITY | 0: the accents alone | 64: the groove as written; 32: without its ghosts | 127: the next groove's hits come in as ghosts |
| CHAOS | 0: the loop exact | 64: a few hits come and go each loop | 127: about a third of the hits move; the kick on the beats never |
| FILL | OFF: the fill only while held | 4: the fill in place of every fourth bar | 16: once every 16 bars |

- VARIATION has 8 notches, at 0, 18, 36, 54, 73, 91, 109 and 127: on a notch, the groove as written (the knob shows
  `3/8`). Between two notches, each hit of the next groove comes in at its own point, always the same: the blend is
  the same whenever you come back to it.
- FILL held (FX held + black key 1) plays the fill from the next step, whatever FILL is set to, until you let go.
- The fill keeps the groove's hats (HAT's pads 3, 4, 12, 15 and 16) going under its own hits.
- At most three hits sound at once, the lowest pads first: the kick is never cut by a hat. In a fill, its own hits
  first, then the hats: a tom roll is never cut by a hat.
- Each groove has its own swing, on top of GLO's.

## The styles

| Style | The groove |
| --- | --- |
| HOUSE | Kick on every beat, clap on 2 and 4, open hat on the offbeats; shaker, rim and congas on the busier ones. |
| TECHNO | A dry four on the floor, offbeat hats, a repeated rim and tom figure. |
| BREAKS | The Amen and Funky Drummer spirit: the kick doubled round beat 3, the snare on 2 and 4 with ghost pickups. |
| HIP-HOP | Boom bap: a heavy, swung kick, the snare on 2 and 4. |
| TRAP | A sparse synth kick, clap and snare on 3 (half time), hat rolls. |
| AFRO | Afro house: kick on the beats, a bell timeline, congas, shaker. |
| LATIN | The son clave on the rim, tresillo kick, bell and congas; timbales in the fill. |
| DUB | One drop: kick and rim on beat 3, beat 1 left empty, open hats. |
| DRUM&BASS | The two-step: kick on 1 and the and of 3, snare on 2 and 4, ghosts; best at 170 BPM. |
| 2-STEP | UK garage: the kick on 1 and step 11, no four on the floor, swung hats. |
| DISCO | Four on the floor, open hat on the offbeats, snare on 2 and 4. |
| FUNK | The one: a syncopated kick, ghosted snare, 16th hats. |
| ROCK | Kick on 1 and 3, snare on 2 and 4, 8th hats; open hats on the busiest. |
| ELECTRO | The 808 way: synth kick and clap in syncopation, bell, toms. |

The grooves use the pads' places in the default kit: 1 BD, 2 SN, 3 CH, 4 OH, 5 RIM, 6 CLAP, 7–9 the toms, 10–12 the
synth BD, SN and HH, 13 CONGA, 14 COWBELL, 15 SHAKER, 16 RIDE. A kit of your own plays them on its own sounds.

## The scene

![JUKEBOX on a kit: the record seen at an angle, a groove a pad, the hits as blocks, the arm in front, the crate of 14 sleeves behind with HOUSE raised, BAR 2 and 3/8 on top, FILL /4 below](img/source-jukebox.png "JUKEBOX")

The groove is a record seen at an angle. Each pad the groove plays has its own ring, the lowest pad outermost, and each
hit is a block on it: tall with a white top for an accent, medium for a hit, low for a ghost; orange the kick, cyan
the snares, claps and rims, yellow the hats and ride, green the toms and percussion. The record turns a step at a
time under the arm, and the hit playing lights pink. Behind, the crate holds the 14 styles' sleeves, the style's
raised in its colour, also the label's. On top, the bar and the groove on its notch; below, FILL's period. The fill's
bar is drawn in orange and marked FILL. CHAOS makes the blocks shake, the ones it moved the most; DIV turns the record
faster or slower.

![JUKEBOX's GROOVE page: DENSITY 64, CHAOS 0, FILL 4](img/source-jukebox-groove.png "GROOVE")

## On a kit and on a synth

On a kit, every pad the groove uses plays, and the PART page is gone. On a synth, PART picks the part the track
plays, at NOTE: KICK (pads 1 and 10), SNARE (2, 5, 6 and 11), HAT (3, 4, 12, 15 and 16) or PERC (the others). The
other parts' rings dim, and the label shows the note. A track a part makes a band: a bass drum on one synth, hats on
another, all from the same style.

![JUKEBOX on a synth: the PART page, KICK and C2; the kick's ring lit, the others dim, C2 on the label](img/source-jukebox-part.png "PART")

## GRID and PRESET

In SEQ, REC once (GRID): the white keys 1–14 pick the style, the black keys 1–8 the groove, VARIATION on its notch.
The keys show the styles and grooves, the style and the groove on its notch lit.

PRESET steps through the 14 styles on any page; VARIATION stays.

## Recipes

| Effect | Settings |
| --- | --- |
| A groove that builds | VARIATION up a notch every 8 bars (black keys in GRID) |
| A sparse version | DENSITY 32: the ghosts out, the hits kept |
| A loop that breathes | CHAOS 30: a hit or two change each loop |
| A break before the drop | FILL OFF, then FX held + black key 1 on the last bar |
| A groove to edit | PRINT it (SEQ held, black key 5 twice), then edit the steps |

**Inspired by** the reference rhythms of each style: the Amen break (The Winstons, 1969) and Funky Drummer (James
Brown, 1970) as [taken apart by Ethan Hein](https://ethanhein.substack.com/p/building-the-amen-break); the
[son clave](https://en.wikipedia.org/wiki/Clave_(rhythm)); the [one drop](https://en.wikipedia.org/wiki/One_drop_rhythm);
[2-step garage](https://en.wikipedia.org/wiki/2-step_garage); and the TR-808 electro of Planet Rock (Afrika Bambaataa,
1982), as [MusicRadar programs it](https://www.musicradar.com/how-to/how-to-program-a-classic-electro-drum-track).

---

[← CIPHER](source-cipher.html)
