# Shortcuts

[← Manual](index.html#pages) · [All pages](index.html#pages)

Every held button and every gesture on one page, each with a link to where it is explained. Hold a button for more
than 0.4 s and the screen shows the same map ([Held buttons show their map](index.html#held-buttons-show-their-map)).
Black keys are numbered 1–11 and white keys 1–16 from the left; `#3` is black key 3.

## Transport and recording

| Gesture | Effect | More |
| --- | --- | --- |
| PLAY | Starts or stops every track; in SONG mode, from the song's first entry. | [Song](index.html#song) |
| REC, short presses | In SEQ on a STEP pattern: off, GRID, NOTES, off. Elsewhere: off, NOTES, off. | [Playing, writing, recording](sequencer.html#playing-writing-recording) |
| REC held + PLAY | LIVE: while playing, at once; stopped, after a bar of count-in (CLICK at COUNT or BOTH) or armed until the first note. | [LIVE](sequencer.html#live) |
| REC, short, in LIVE | Disarms; the pattern keeps playing. PLAY stops and disarms. | [LIVE](sequencer.html#live) |
| GLO held + #1, tapped | TAP TEMPO, from the second tap. | [Global](index.html#s10) |
| SAVE, short | Saves the project (while playing: at the stop). | [Saving](index.html#s11) |

## Held buttons

### HOME

| HOME held + | Effect | More |
| --- | --- | --- |
| white 1–4 | Mutes or brings back track 1–4. | [Tracks](index.html#tracks) |
| SEL + white 1–4 | Solos the track; again, the mutes as they were. | [Tracks](index.html#tracks) |
| white 9–16 | Scene 1–8: stores it if empty, else launches it (at the next bar while playing). | [Scenes](index.html#scenes) |
| SEL + white 9–16 | Stores the scene again over the old one. | [Scenes](index.html#scenes) |
| OCT+, on a KIT | PAD MUTES: white 1–16 mute pads 1–16 of the track. OCT- gives back the mutes and scenes. | [Tracks](index.html#tracks) |

### FX

| FX held + | Effect | More |
| --- | --- | --- |
| white 1–16 | The 16 punch-ins, while held: LOOP 1/8, 1/12, 1/16, 1/32, TAPE STOP, LOW-PASS, HIGH-PASS, SWEEP, BITCRUSH, DOWNSAMPLE, GATE 1/16, AUTO-PAN, DELAY THROW, FREEZE, STUTTER, STUT GATE. | [Punch-ins](index.html#punch-ins) |
| #1 | FILL, while held: the steps with COND FILL play, those with !FILL don't. | [Punch-ins](index.html#punch-ins) |
| #2 | LATCH the punch-ins held and those pressed after; a latched key again lets it go. | [Punch-ins](index.html#punch-ins) |
| #3 | TRACK: the punch-ins pressed next go to the track selected only; again, back to the whole mix. | [Punch-ins](index.html#punch-ins) |
| FX, tapped | Lets every latched punch-in go. | [Punch-ins](index.html#punch-ins) |

### SAVE

| SAVE held + | Effect | More |
| --- | --- | --- |
| white 1–8 | Adds scene 1–8 at the end of the song. | [Song](index.html#song) |
| #1, twice | New project. | [Saving](index.html#s11) |
| #2–#5, twice | Loads project 1–4. | [Saving](index.html#s11) |

### SEQ

| SEQ held + | Effect | More |
| --- | --- | --- |
| white 1–8 | Pattern P1–P8, at the end of the loop while playing. | [Patterns](index.html#patterns) |
| SEL + white 1–8 | The pattern at the next step, at the same place in the bar. | [Patterns](index.html#patterns) |
| #1 | Copies the pattern. | [Patterns](index.html#patterns) |
| #2, twice | Pastes it on the pattern shown. | [Patterns](index.html#patterns) |
| #3 | Copies the track's sound. | [Patterns](index.html#patterns) |
| #4, twice | Pastes it on the track shown. | [Patterns](index.html#patterns) |
| #5, twice | PRINT: a generative source's next loop written into steps (while playing). | [Patterns](index.html#patterns) |
| #6 | Doubles a STEP pattern: LEN x2, the steps copied after them. | [Patterns](index.html#patterns) |
| #8, twice | Starts the track's sound over; the model stays. | [Patterns](index.html#patterns) |

### REC

| REC held + | Effect | More |
| --- | --- | --- |
| PLAY | LIVE (above). | [LIVE](sequencer.html#live) |
| #1 | CLEAR the pattern shown. | [REC held](sequencer.html#rec-held) |
| #2 | CLEAR LOCKS: its p-locks only (the step functions of #8–#11 stay). | [REC held](sequencer.html#rec-held) |
| #3 | UNDO the last clear, draw, paste, take, PRINT…; again, REDO. | [REC held](sequencer.html#rec-held) |
| #4 | VARY a STEP pattern: a few steps changed. | [REC held](sequencer.html#rec-held) |
| #5, then PRESET | EUCLID on a STEP pattern; PRESET for more or fewer hits. | [REC held](sequencer.html#rec-held) |
| #6 | RND PAGE: the page's knobs at random (a STEP pattern: the grid's page). | [Random](sequencer.html#random) |
| #7 | RND ALL: the domain's knobs; in SEQ, the source's content too. | [Random](sequencer.html#random) |
| #8, on EDIT | RND MODEL: another model. | [Random](sequencer.html#random) |
| OCT- / OCT+ | NUDGE a STEP pattern's steps one step left or right. | [REC held](sequencer.html#rec-held) |
| keys, in LIVE | Erase their notes as the pattern crosses them. | [LIVE](sequencer.html#live) |
| OCT-, in LIVE | Clears every step crossed. | [LIVE](sequencer.html#live) |

### GLO

| GLO held + | Effect | More |
| --- | --- | --- |
| #1, tapped | TAP TEMPO. | [Global](index.html#s10) |
| #2, with IN SCALE ON | SPLIT on or off for the track: chords on white 1–7, melody on 8–16. | [Chords on the keys](index.html#chords-on-the-keys) |
| another key | Transposes the synth tracks' steps; the tonic's key puts them back. | [Global](index.html#s10) |

### EDIT, ARP, SEL

| Held + | Effect | More |
| --- | --- | --- |
| EDIT + white 1–4 | Loads the model's preset (LEVEL and PAN kept). | [Presets](index.html#presets) |
| ARP + keys | Latch: the notes stay in the arpeggio, until a key without ARP. | [ARP](index.html#arp) |
| SEL + steps, in GRID | Selects steps (below). | [Several steps at once](sequencer.html#several-steps-at-once) |
| SEL + white *n*, in NOTES | The cursor to step *n* of the page. | [NOTES](sequencer.html#notes) |
| SEL + K1–K4, in NOTES | P-locks the step under the cursor; SEL + SELECT turns the p-lock pages. | [NOTES](sequencer.html#notes) |
| SEL, short, on SONG | Removes the entry shown. | [Song](index.html#song) |

## Editing steps

### GRID (SEQ, REC once)

| Gesture | Effect | More |
| --- | --- | --- |
| white key, short | An empty step: pastes the clipboard. A lit step: cuts it to the clipboard. | [GRID](sequencer.html#grid) |
| OCT- / OCT+ | The page of steps: 1–16, 17–32… | [GRID](sequencer.html#grid) |

### A held step

| Step held + | Effect | More |
| --- | --- | --- |
| white keys | Its notes, a chord up to POLY (a KIT: its pads, four at most). | [A held step](sequencer.html#a-held-step) |
| #1 … #5, then PRESET | Picks a function, PRESET sets it: #1 RATCHET, #2 VEL, #3 PROB then COND, #4 NOTE, #5 LEN then MICRO. | [Step functions](sequencer.html#step-functions) |
| #6 / #7 | SLIDE / ACCENT on or off. | [Step functions](sequencer.html#step-functions) |
| #8, then PRESET | PULSE, a press again HOLD, then JUMP. | [RHYTHM](sequencer.html#rhythm) |
| #9, then PRESET | RAMP UP, then RAMP DOWN, RANDOM, TONALITY (a synth). | [PITCH](sequencer.html#pitch) |
| #10, then PRESET | BEND: one of ten shapes. | [BEND](sequencer.html#bend) |
| #11, then PRESET | PARAM, a press again FUNC: on one pass in N. | [SPARK](sequencer.html#spark) |
| OCT+ / OCT- | One step longer or shorter, up to 8 steps. | [A held step](sequencer.html#a-held-step) |
| K1–K4 | P-locks of the page shown; SELECT turns the pages. | [P-locks](sequencer.html#p-locks) |

### Several steps (SEL held, in GRID)

| SEL held + | Effect | More |
| --- | --- | --- |
| steps | Adds or takes out a step; the first is the reference. | [Several steps at once](sequencer.html#several-steps-at-once) |
| a black key, then PRESET | Every step takes the reference's value (#4 NOTE: transposes them all). | [Several steps at once](sequencer.html#several-steps-at-once) |
| #6 / #7 | SLIDE / ACCENT on the reference, and on every step. | [Several steps at once](sequencer.html#several-steps-at-once) |
| K1–K4 | The same p-lock on every step. | [Several steps at once](sequencer.html#several-steps-at-once) |
| OCT+ / OCT- | Each step one step longer or shorter. | [Several steps at once](sequencer.html#several-steps-at-once) |

### NOTES (SEQ, REC twice)

| Gesture | Effect | More |
| --- | --- | --- |
| keys | Write the note or chord on the cursor's step; the cursor moves on. | [NOTES](sequencer.html#notes) |
| PRESET | Moves the cursor; a notch without a key: a rest. | [NOTES](sequencer.html#notes) |
| key held + PRESET | A long note, one step a notch. | [NOTES](sequencer.html#notes) |
| K1–K4 | Set the cursor's step: NOTE, LEN, VEL, PROB… (SELECT: three pages). | [NOTES](sequencer.html#notes) |

## Keys with SPLIT on

| Gesture | Effect | More |
| --- | --- | --- |
| #1–#5, held with a chord | 7, SUS2, SUS4, ADD9, INV; two at once add up. | [Chords on the keys](index.html#chords-on-the-keys) |

## Each source's gestures

The generative sources have their own gestures in GRID and with PRESET, on their pages: [ATLAS](source-atlas.html) ·
[FLEET](source-fleet.html) · [COLONY](source-colony.html) · [LOOM](source-loom.html) ·
[CADENCE](source-cadence.html) · [LATTICE](source-lattice.html) · [MOONS](source-moons.html) ·
[IMPROV](source-improv.html) · [CIPHER](source-cipher.html) · [JUKEBOX](source-jukebox.html).
