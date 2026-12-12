# Sequencer

[← Manual](index.html#s8) · [All pages](index.html#pages)

This page is about STEP patterns, the ones you write yourself. Press SEQ: the STEPS page shows the pattern's
current page of 16 steps as blocks on a 4 x 4 plateau, each with its note on top and as high as its velocity.

| Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| STEPS | LEN, 1–64 steps | DIV, 1/32 to 1/1 | PATH | SOURCE |
| XY (PATH XY only) | X LEN, 1–4 | X DIV | Y LEN, 1–4 | Y DIV |

- **LEN** is the pattern's length, **DIV** the length of a step. The DIVs are 1/32, 1/16T, 1/16, 1/8T, 1/8, 1/4T,
  1/4, 1/2 and 1/1; T is a triplet. The steps count from PLAY ([Patterns](index.html#patterns)): a LEN changed while
  playing, then put back, finds the track in step with the others again.
- **SOURCE** changes where the pattern's notes come from ([Sources](index.html#s9)). Each pattern keeps its own steps whatever its
  source.
- **PATH** is the order the steps play in. A path draws itself on the plateau as arrows. With a LEN under 16, a
  path takes its first LEN places: SNAKE, COLUMNS and SPIRAL can reach a step beyond LEN, and the plateau lights the
  steps the path plays.

| PATH | Order |
| --- | --- |
| FWD | 1 to LEN. |
| REV | LEN back to 1. |
| PING-PONG | Forwards then backwards, without repeating the ends. |
| SNAKE | Each page's rows of four, every other row backwards. |
| COLUMNS | Each page's 4 x 4 grid, column by column. |
| SPIRAL | Each page's 4 x 4 grid, in a spiral from the corner to the centre. |
| RANDOM | A random step each time. |
| XY | Two clocks on the 4 x 4 grid: X walks along a row at X DIV, over X LEN steps; Y moves to the next row at Y DIV, over Y LEN rows. |

![The STEPS page: five blocks marked C, LEN 16, DIV 1/16, PATH FWD, SOURCE STEP, GRID in the header](img/seq-steps.png "STEPS, on the grid")

![PATH PING-PONG while playing: the step playing in pink, STEP 13 above the plateau](img/seq-path.png "A path, playing")

![The XY page: X LEN 4, X DIV 1/16, Y LEN 4, Y DIV 1/4](img/seq-xy.png "XY")

**Inspired by** [René](https://www.makenoisemusic.com/modules/rene) by Make Noise: a 4 x 4 grid of notes walked by
two clocks, one along X and one along Y.

## Playing, writing, recording

Without REC, the keys play the track, in SEQ too: you can look for an idea while the pattern plays. REC makes them
write, in one of three ways. Short presses on REC go round:

| Where | Short presses on REC |
| --- | --- |
| SEQ, a STEP pattern | off, GRID, NOTES, off |
| Other domains | off, NOTES (LIVE while playing), off |

- **GRID**: the 16 white keys are the 16 steps of the page.
- **NOTES**: a cursor walks through the pattern; the keys write the notes of the step under it.
- **LIVE**: what you play is recorded where it falls, while the pattern plays. Hold REC and press PLAY.

PLAY starts and stops. In GRID and NOTES there is no count-in, and stopping keeps the mode; stopping ends LIVE.

The keys play at a fixed velocity of 100; set a step's velocity afterwards. The last note or chord you played without
REC (keys held together) goes to the *clipboard*, ready to paste on a step. The clipboard is shared by the four
tracks; at the start it holds C4, and on a kit a pasted note becomes pad 1.

## GRID

In SEQ, press REC once. The white keys are the steps of the page shown; OCT- and OCT+ turn the page (1–16, 17–32…).
It works stopped or playing. A short press is a press released with nothing turned meanwhile.

- A short press on an empty step pastes the clipboard on it.
- A short press on a lit step cuts it: its content goes to the clipboard and the step is emptied.
- To move a step, cut it, then press where it goes. To copy it, cut it, then paste it back and on every other step.

The clipboard holds a whole step: notes, velocity, length, functions and p-locks.

## A held step

| While a step is held | Effect |
| --- | --- |
| white keys | Write its notes, a chord up to POLY (the natural notes; for sharps, use NOTES). On a kit, they add or remove pads, four at most. |
| black keys | Pick a function (below); 6 and 7 switch SLIDE and ACCENT. |
| PRESET | Sets the function picked (VEL first). |
| OCT+ / OCT- | Its length: one step more or less, up to 8 steps. A step written by hand lasts half a step, so the first notch ties it to the next one. |
| K1–K4 | P-locks of the page shown (below). |
| SELECT | Turns the p-lock pages. |

The plateau lifts the held step and shows its functions beside it. A long note draws a green band on the floor
towards the steps it covers, filled in pink while it sounds.

![A held step: the functions RATCHET, VEL, PROB, COND, NOTE, LEN, MICRO, SLIDE, ACCENT listed, VEL picked](img/seq-held.png "A held step")

## Step functions

Each black key carries a family of functions: a press picks its first function, another press the next one. PRESET
sets it. Black keys 6 and 7 are different: they switch SLIDE and ACCENT on or off at once, and PRESET goes on setting
the function picked before.

| Black key | Function | Values |
| --- | --- | --- |
| 1 | RATCHET | 1–4: the step's notes repeated within the step. |
| 2 | VEL | 1–127. |
| 3 | PROB, then COND | PROB: 0–100 %, by 5 %. COND: below. |
| 4 | NOTE | The step's note, the whole chord moving with it. |
| 5 | LEN, then MICRO | LEN: in eighths of a step, up to 8 steps. MICRO: −11 to +11, in 24ths of a step, early or late. |
| 6 | SLIDE | On or off: the note is tied to the next step's, which plays without a new attack (and glides to it with GLIDE). |
| 7 | ACCENT | On or off: the velocity goes up by 32 and the envelope moves the filter 1.5 times as far. |
| 8 | PULSE, then HOLD, then JUMP | RHYTHM: [below](#rhythm). |
| 9 | RAMP UP, RAMP DOWN, RANDOM, then TONALITY | PITCH: [below](#pitch). |
| 10 | BEND | BEND: [below](#bend). |
| 11 | PARAM, then FUNC | SPARK: [below](#spark). |

COND decides on which loops the step plays, before PROB:

| COND | The step plays… |
| --- | --- |
| NONE | Always (then PROB decides). |
| FIRST | On the first loop only, after PLAY or a pattern change. |
| !FIRST | On every loop but the first. |
| PRE | If the last step with a condition or a PROB on this track played. |
| !PRE | If it did not. |
| FILL | Only while FILL is held: FX held and black key 1 held. |
| !FILL | Except while FILL is held. |
| A:B | On loop A of every B: 1:2 every other loop from the first, 2:4 the second loop of four… B goes from 2 to 8. |

For example: hold a step, press black key 3 for PROB, press it again for COND, turn PRESET to 1:2.

![The held step with PROB at 50 %](img/seq-held-prob.png "PROB 50 %")

### RHYTHM

Black key 8 changes how the track moves on from the step: it can stay on it, or jump. The panel lists the three
functions, and the steps that have one show a blue band at their foot.

| Function | Values | The step… |
| --- | --- | --- |
| PULSE | OFF, 1–9, RND | Plays again, once a step, that many more times before the track moves on. |
| HOLD | OFF, 1–9, RND | Keeps the track that many steps, with one attack held all along, whatever its LEN (with RATCHET, its last hit). |
| JUMP | OFF, START, STEP 5, STEP 9, STEP 13, FWD, BACK, FWD/BACK, STAY, ALIGN, RND | Sends the track elsewhere after it. |

- RND draws 1–9 anew each time the track reaches the step.
- With PULSE and HOLD both, the track stays on the step for PULSE + 1 or HOLD steps, whichever is more, with an
  attack every HOLD steps.
- JUMP comes after the repeats. START, STEP 5, 9 and 13 go to that step of the path (on a shorter pattern, counted
  round from the start: STEP 13 of 11 steps is the 2nd). FWD skips the next step, BACK plays the one before again,
  FWD/BACK does either, RND goes anywhere in LEN, STAY plays the step again and again, ALIGN puts the track back where
  it would be without its repeats and jumps.
- COND and PROB decide once, as the track reaches the step: its repeats all play, or none.
- Repeats and jumps make the track drift from the others. A jump onward over the end of the loop (START, STEP 5–13,
  FWD, RND landing on or before the step) is a new loop for COND; repeats, BACK, STAY and ALIGN are not. STOP and
  PLAY bring the track back in line. A pattern asked comes in at the end of the loop the others keep, and starts from its first step,
  in line.
- Only on a STEP pattern. CLEAR LOCKS (REC held, black key 2) keeps them; a step cut and pasted takes them along.

![A held step: PULSE 2, JUMP BACK](img/seq-held-rhythm.png "RHYTHM")

**Inspired by** the step components of the [OP-Z](https://teenage.engineering/guides/op-z) and the
[OP-XY](https://teenage.engineering/guides/op-xy/step-components) by teenage engineering: pulse, pulse hold and jump.

### PITCH

Black key 9 changes the note a step plays, each time it plays: a press picks RAMP UP, the next ones RAMP DOWN
(RAMP DN on the screen), RANDOM and TONALITY (TONAL). Only on a synth's track: on a KIT the key does nothing. The steps that
have one show a pink band above RHYTHM's blue one, and the panel lists, in pink below, the step's functions
of the other families.

| Function | Values | The step… |
| --- | --- | --- |
| RAMP UP | OFF, 2/1OCT … 6/1OCT, 2/3OCT … 6/3OCT | Climbs N notes spread from its note to 1 or 3 octaves higher, in the project's scale: each time it plays, the next one, then from the start again. |
| RAMP DOWN | The same | Goes down the same way. |
| RANDOM | The same | Plays one of those N notes at random. |
| TONALITY | OFF, IGNORE, OCT, 5TH, 3RD, +1, -1, SNAP33, SNAP66, SNAP100 | IGNORE: the live transposition (GLO held) leaves it. OCT: an octave up. 5TH, 3RD: a fifth, a third up in the scale. +1, -1: a semitone. SNAP: a note out of the scale goes to the nearest one in it (down when two are as near), a third, two thirds or all of the times. |

- Each time it plays counts: the step reached, each PULSE repeat, each RATCHET hit. PULSE with a RAMP makes an
  arpeggio. A chord moves as a block. The ramps start over at PLAY.
- Several of RAMP UP, RAMP DOWN and RANDOM on a step add up.

![A held step: RAMP UP 3/1OCT, its PULSE in pink below](img/seq-held-pitch.png "PITCH")

**Inspired by** the same step components: ramp up, ramp down, random and tonality, in the current scale as on the OP-XY.

### BEND

Black key 10 bends the note a step plays while it sounds: PRESET picks one of ten shapes. The curve runs over the
note's length (LEN, HOLD, or each RATCHET or PULSE hit); its highest point is two notes of the project's scale above
the note, its lowest two below (a KIT: two semitones, pads have no scale). The glide is smooth, and each note of a
chord bends from its own pitch. The steps that have one show a green band above PITCH's pink one, and the panel lists,
in pink below, the step's functions of the other families.

| Value | The note… |
| --- | --- |
| DOWN UP | Dips, then comes back up. |
| UP DOWN | Rises, then comes back down. |
| BUMP DN | Dips briefly at the start, then stays on its pitch. |
| BUMP UP | Rises briefly at the start. |
| SPR OUT | Wobbles more and more (SPRING OUT). |
| SPR IN | Wobbles less and less, down to its pitch (SPRING IN). |
| FADE DN | Glides down to the end. |
| FADE UP | Glides up to the end. |
| RND 1 | One of the eight above, drawn at each hit. |
| RND 2 | Glides through three heights drawn at each hit, then back to its pitch. |

![A held step: BEND SPR OUT, its PULSE, JUMP and RAMP UP in pink below](img/seq-held-bend.png "BEND")

**Inspired by** the bend step component of the [OP-XY](https://teenage.engineering/guides/op-xy/step-components):
its ten shapes, here two notes of the scale deep.

### SPARK

Black key 11 lets a step keep part of what it has for some of its passes only: a press picks PARAM, the next FUNC. A
pass is each time the pattern reaches the step (a PULSE repeat or a RATCHET hit is not a new one), counted from PLAY
and again from a new pattern's start. With the ARP on, the arp's notes follow their step's pass.
The steps that have one show a yellow band at the top, and the panel lists, in pink below, the step's other functions.

| Function | Values | The step… |
| --- | --- | --- |
| PARAM | OFF, 1/2 … 1/9, RND | Plays its p-locks (sound, pads, ARP, effects) on its first pass, then one pass in N; on the others, the track's settings. RND: on one pass in two, at random. The punch-ins stay. |
| FUNC | The same | Plays its RHYTHM, PITCH and BEND functions on the same passes only; on the others, a plain step (a ramp waits). |

- To play the step itself once in N passes, COND (black key 3, A:B) does it.
- Works on a KIT as on a synth.

![A held step: PARAM 1/4, its PULSE, JUMP and RAMP UP in pink below](img/seq-held-spark.png "SPARK")

**Inspired by** the parameter spark and component spark step components of the
[OP-Z](https://teenage.engineering/guides/op-z/step-components) and the
[OP-XY](https://teenage.engineering/guides/op-xy/step-components).

## P-locks

While a step is held, K1–K4 lock the knobs of a sound page to that step only: the step plays with its own value, the
others with the page's. SELECT turns the pages: ENGINE, SOUND, ADSR, FILTER, LFO, LFO 2, INSERT, MIX, ARP (a kit:
PAD, ADSR, FILTER, LFO, LFO 2, INSERT, MIX). A pattern holds up to 128 p-locks; past that, the header says `LOCKS FULL`.

On a kit, PAD locks TUNE, HARM, TIMB and DECAY for every pad of the step: a hat more open on one step, a tom higher.
Its knobs start from the step's first pad. Two pads on the step take the same values. In LIVE, a PAD knob turned in
EDIT locks only the steps that play the pad it sets.

## Several steps at once

Hold SEL and press steps: each press adds the step to the selection or takes it out, without switching it on or
off. The first one is the reference, whose functions are shown. Still holding SEL:

- a black key and PRESET: every step takes the reference's value, as you turn it (all at PROB 50 %, say);
- black key 4 (NOTE) and PRESET: every step's notes move by as much, a melody transposed: in semitones, or with GLO's
  IN SCALE ON in degrees of the scale (the notes stay in it). The selection holds the page shown: a pattern of 64
  steps moves a page at a time;
- black key 6 or 7: SLIDE or ACCENT switches on the reference, and every step takes its new value;
- K1–K4: the same p-lock on every step;
- OCT+ / OCT-: each step one step longer or shorter.

Letting go of SEL clears the selection.

![SEL held: steps 1 and 4 selected, in orange](img/seq-select.png "A selection")

## NOTES

In SEQ, press REC twice (once in other domains). Every key is a note, black keys included, and the header shows
`NOTES` with the cursor's step. The keys light the notes already on that step.

- **Move the cursor** with PRESET, across the whole pattern; the plateau turns its page by itself. Hold SEL and press
  white key *n* to jump to step *n* of the page.
- **Play a note or a chord** to write it. On an empty step, the step is made (velocity 100, half a step long). On a lit
  step, only the notes change: velocity, length, functions and p-locks stay.
- The cursor moves on by the step's length when you let go of the last key. To fix a mistake, PRESET one notch back
  and play again.
- **A long note**: hold the key and turn PRESET, one step a notch.
- **A rest**: turn PRESET one notch without a key.
- **Set the step under the cursor** with K1–K4 directly, on three pages before STEPS (SELECT turns them). Turning a
  knob on an empty step makes it.
- Its p-locks: hold SEL and turn K1–K4; SEL and SELECT for the p-lock page.

| NOTES page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| 1 | NOTE, the whole chord | LEN | VEL | PROB |
| 2 | RATCHET | COND | MICRO | — |
| 3 | SLIDE | ACCENT | — | — |

SLIDE and ACCENT: right is on, left is off. In SEQ, NOTES works while playing too, and stopping keeps it. Out of SEQ,
it works stopped; PLAY then switches to LIVE (with the count-in if CLICK has one). While NOTES is on, PRESET moves
the cursor and changes neither the pattern, the model nor the insert.

![NOTES: the cursor's sight on step 1, NOTE C4, LEN 4, VEL 100, PROB 100 %](img/seq-notes.png "NOTES")

## LIVE

- **Playing**: hold REC and press PLAY; the pattern keeps playing. Out of SEQ, arming REC while playing is enough.
- **Stopped, with a count-in** (GLO SCALE, CLICK at COUNT or BOTH): hold REC and press PLAY. A bar of count-in, then
  the recording. A note played just before step 1, within half a step, lands on step 1.
- **Stopped, without**: hold REC and press PLAY to arm (`ARM`). The first note starts the pattern on step 1.

Each note goes to the nearest step, and GLO's QUANT says how far it is pulled to it (OFF, 50 %, 100 %). A note held
keeps its length up to 8 steps, measured from where QUANT puts its start, so it still ends where you let go. The
knobs you turn become p-locks, and the punch-ins you hold are written on the steps they cross.

To erase while playing:

- hold REC and press keys: they don't sound, and their notes are taken off the steps the pattern crosses;
- hold REC and OCT-: every step crossed is cleared.

REC (short) disarms and the pattern keeps playing. PLAY stops and disarms.

## REC held

![REC held: #1 CLEAR, #2 CLEAR LOCKS on the pattern shown, #3 UNDO, #4 VARY, #5 EUCLID, #6 RND PAGE, #7 RND ALL, OCT NUDGE THE STEPS, + PLAY for LIVE, TAP for GRID > NOTES > OFF](img/seq-rec-map.png "REC's map")

| REC held + | Not in LIVE or ARM | In LIVE |
| --- | --- | --- |
| PLAY | LIVE, with the count-in or armed | — |
| black key 1 | CLEAR: empties the pattern shown | — |
| black key 2 | CLEAR LOCKS: removes its p-locks and punch-ins; the step functions of black keys 8–11 stay | — |
| black key 3 | UNDO: the last CLEAR, CLEAR LOCKS, draw, paste or take put back; again, done again | — |
| black key 4 | VARY a STEP pattern: a few steps changed, the rest kept | — |
| black key 5 | EUCLID on a STEP pattern; then PRESET, REC still held: more or fewer hits | — |
| keys | — | erase their notes as the pattern crosses them |
| OCT- | NUDGE: steps 1 to LEN one step left (step 1 goes last) | clears every step crossed |
| OCT+ | NUDGE: steps 1 to LEN one step right (the last goes first) | — |

EUCLID spreads hits as evenly as it can over steps 1 to LEN, from a place drawn at random: 3 hits in 8 make the
tresillo, 5 in 16 a bossa-like line. It draws a quarter to a half of LEN; turn PRESET while still holding REC for more
or fewer, from 1 to LEN (`EUCLID 5/16`). A step that was on stays as written, a new one plays the tonic (in the octave
OCT gives the keys), and a step turned off keeps its notes for the next draw. REC held and black key 3 gives the
pattern back.

On a kit, EUCLID writes one pad only, the last one played (`PAD 3` in EDIT's header): tap it first. The pad goes in the
hits' steps (a step holds 4 pads at most) and out of the others; the other pads stay where they are. Draw the kick,
then tap the hat and draw it, then the clap: three rhythms on one pattern.

**Inspired by** Godfried Toussaint's [The Euclidean Algorithm Generates Traditional Musical
Rhythms](http://cgm.cs.mcgill.ca/~godfried/publications/banff.pdf): Bjorklund's even spreading of hits over steps.

VARY changes a few steps of a STEP pattern and keeps the rest: one change per 16 steps of LEN, two at least. A change
moves a step's notes a degree of the scale up or down, moves the step to the one beside it (an empty one, and neither
with p-locks), or nudges its VEL, MICRO (by 2 to 5) or PROB (70–90 %, or back to 100 %). The header says `VARIED`.
Press it again for more change, or UNDO to go back: it sits between leaving a loop alone and RND PAGE, which draws
the page anew. On a kit, VARY changes the last pad played only: one of its hits moves to the step beside, or one is
added or taken away; the other pads stay.

NUDGE moves a STEP pattern's steps with their p-locks, `STEPS LEFT` or `STEPS RIGHT`: a hat line onto the offbeat, a
LIVE take played a step late put back on the beat.

UNDO puts back what the last CLEAR, CLEAR LOCKS, NUDGE, VARY, EUCLID, draw (black keys 6–8), paste (SEQ held, black keys 2 and 4),
x2 or PRINT changed, or the last LIVE take or NOTES session: the pattern, the track's sound and pads, or GLO's settings,
as they were just before. The header says `UNDONE`; press again for `REDONE`, and so on. It keeps one action only, the
last, and what you changed by hand since that action goes back with it. A take counts from its first note, lock or
erase: entering LIVE or NOTES and leaving without writing keeps the UNDO before it. It keeps the one pattern the take
wrote first: a take that goes on into another pattern (a song, a scene, another track) is taken back on that first one
only. In LIVE, REC held erases notes, so
undo a take once it has stopped. A SAVE ends it: then the header says `NOTHING TO UNDO`.

## Random

![REC held on EDIT: #6 RND PAGE, #7 RND ALL and #8 RND MODEL lit beside CLEAR; RANDOM PAGE in the header](img/seq-random.png "REC's map on EDIT, after black key 6")

Hold REC and press a black key of the second group of three to draw values at random, on any page:

| REC held + | Draws |
| --- | --- |
| black key 6 (RND PAGE) | the knobs of the page shown; on CHORD, STEP (LATTICE) and MOON, the item under PRESET's cursor too; on a STEP pattern, the 16 steps of the grid's page shown (OCT- / OCT+), nothing else |
| black key 7 (RND ALL) | the knobs of every page of the domain shown; in SEQ, the source's content too (below) |
| black key 8 (RND MODEL) | another model, on EDIT only (a synth may become a KIT, and back) |

Each knob is drawn anywhere in its range; a knob that picks (a preset, a chord, an arpeggio) lands on a whole choice.
The header shows `RANDOM PAGE`, `RANDOM ALL` or `RANDOM MODEL`. To try another model with new settings: black key 8,
then black key 7.

Never drawn, so that a draw never silences the track nor changes what it is:

| Knob | Why |
| --- | --- |
| SOURCE | it would change the source, and so the pages being drawn |
| MODEL | black key 8 draws it |
| SOUND's POLY | the number of voices |
| MIX's and KIT's LEVEL | the track could go silent or clip |
| TEMPO | the whole project's speed |
| STEPS' LEN and PATH, the XY page | LEN comes with black key 7's new pattern; an XY path could hold the pattern on one step |
| ATLAS's LEN | a length drawn would break the bar |
| HOME (TRACKS, SONG) | the mix and the arrangement, not the sound |

In SEQ, black key 7 also draws the source's content:

- STEP: a new pattern, DIV drawn and LEN 16, 32, 48 or 64 (whole pages of the grid); PATH and the XY page are kept.
  The steps and their p-locks are cleared, then each step is lit at a density drawn between 25 and 75 %, as a step
  made by hand, with a note of the project's scale between C3 and C5 and a velocity from 60 to 127. Black key 6 does
  the same on the grid's page shown only: keep the pages you like, draw the others again.
- STEP on a kit: only the last pad played (`PAD 3` in EDIT's header) is drawn, as EUCLID does: it leaves the steps and
  comes back on some at a density drawn (4 pads a step at most); the other pads and LEN stay. Tap the pad first, draw
  it, then the next one.
- CADENCE: the 8 chords. LATTICE: the 8 steps. MOONS: every moon. LOOM: every cell of every lane.

The other sources have only their knobs. The keys do nothing (unlit on the map) in LIVE, where REC held erases notes;
with a step, a selection or a cell held, where the knobs set those; on HOME. Black key 3, REC still held, undoes a draw
([REC held](#rec-held)).

## Recipes

| I want to… | I do… |
| --- | --- |
| put a kick on the four beats | Play the kick pad without REC, then SEQ, REC (GRID), and press steps 1, 5, 9, 13. |
| enter a melody note by note | SEQ, REC twice (NOTES), play; PRESET for a rest, a key held + PRESET for a long note. |
| write a chord with sharps | NOTES, cursor on the step, play the chord. |
| change a step's notes, keep its settings | NOTES, cursor on the step, play the new notes. |
| move a step | GRID: press it (cut), then press where it goes. |
| hold a note three steps | GRID: hold the step, OCT+ twice. |
| push a note late by 1/24 | Hold the step, black key 5 twice (MICRO), PRESET. |
| set four steps to 50 % | GRID, hold SEL, press the four steps, black key 3 (PROB), PRESET. |
| record as I play, no count-in | Stopped: hold REC, press PLAY, then play: the pattern starts with the first note. |
| remove a wrong hi-hat while playing | In LIVE, hold REC and the hi-hat's key while the pattern passes it. |
| empty the pattern | Hold REC, press black key 1. |
| find a shortcut | Hold the button: its map shows. |

**Inspired by** Elektron's sequencers ([Digitakt manual](https://www.elektron.se/support-downloads/digitakt)):
the 16 keys as the steps, parameter locks, trig conditions (A:B, 1ST, PRE and their negations) and micro timing.
QUARTZ's COND has no NEI, and its PROB is a function of its own beside COND. The gestures around the
clipboard (paste the last note, cut to move, hold to hear) and SEL as a shift come from the
[OP-Z](https://teenage.engineering/guides/op-z).
