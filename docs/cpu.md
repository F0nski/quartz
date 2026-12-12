# CPU on the FM-1

Measured on the author's FM-1 (360 MHz, two cores, 256-frame blocks at 44.1 kHz). The GLO CPU page shows each
core's load and LOST BLOCKS; a step is validated only with zero lost blocks in its worst case.

## Costs by function

What each part of a block costs, in % of a 256-frame block on one core (5.8 ms), from the measurements logged below.
The log keeps how each was measured.

| Part | Where | Cost |
|---|---|---|
| A voice, by engine (audio.c MODEL_COST) | split across the cores | ORATOR 5, ARCADE 6, PRISM 8, SWEEP and PIPE 11, BASS DRUM 12, HEX, MOON, CROWD and HI-HAT 13, the others 14-16, FACETS 20, CHLADNI 21; the voices core 1 renders cost ~10-20 % more (a 6-OP 15-18, a CHLADNI 22-25) |
| A voice's filter, envelopes, LFOs | with the voice | inside the figures above |
| A voice's engine change (a KIT pad, a steal) | core 1, between segments | 1 on average, 4 at most |
| The knobs reaching the voices (set_patch, vparam, mod_set) | core 1, before the voices | 1 for six voices |
| The sequencer (seq_block, the sources, arp, the events' sort) | core 1, before the voices | ~5 on average, ~10 on a block that starts steps |
| Reverb | core 2, beside the voices (first segment) | 6 |
| The tracks' inserts and punch-ins (two PHASERs) | split across the cores, after the voices | ~10 on one core; ~5 each split |
| Delay | core 1, after the voices | 1 |
| The mix's punch-ins, compressor, limiter | core 1, after the voices | 3 |
| The screen, the UI | main loop, between blocks | not in the block |
| Core 1 waiting for core 2's voices | core 1 | 5-8 on average: the voices split by whole voices |

A block's time on core 1 is the sequencer, then the longer of the two cores' voices, then the effects: the waiting
counts. The worst case (worst_case.py) runs at ~80 % on core 1 on average and ~98 % in its slowest blocks.
The constants start from a 4 KiB boundary after the code (fm1.toml o2_first): code that grows past one moves the image
4 KiB up. The app slot is 581 564 B; FLEET's tables in 16 bits brought the image to 545 012 B.

| Case | Core 1 / core 2 | Lost blocks |
|---|---|---|
| MODAL × 6 | 69 % / 63 % | 0 |
| ADDITIVE and mixed models × 6 | 50 % / 50 % | 0 |
| Step 2 worst case (ratchets, p-locks, scene launches) | not recorded | 0 |
| Step 4 worst case (KIT on GRIDS, MARBLES, two heavy POLY tracks) | not recorded | 0 |
| Step 3a (filter, LFO, arp; played by ear, worst case not run) | not recorded | not recorded |
| Step 3b: MODAL x 6 (two POLY 3 tracks), delay and reverb | 82 % / 74 % (effects 6 %) | 0 |
| Step 3b: the same, two PHASER inserts, COMP | 87 % / 71 % (effects 13 %) | 0 |
| Step 3c: the 16 punch-ins held one by one, recorded and played back (with step 5a's case) | see step 5a | 0 |
| Step 5a: MODAL and 6-OP A (POLY 3 each, 6 voices), delay, reverb, two PHASER, COMP, the planet on ENGINE (29 fps) | 64 % / 43 % (effects 12 %) | 0 |
| Steps 5b and 5c, scripted over USB (below): MODAL and 6-OP A, POLY 3, a 3-note chord on each of 16 steps, delay, reverb, two PHASER, COMP; 5b's firmware | 61-64 % / 46-48 % | 0 |
| The same, 5c's firmware as first built (the audio code moved in the flash) | 74-84 % / 53-65 % | 2-8 a minute, scene or not |
| The same, 5c with the audio code placed (o2_first, the screen's code last), MODAL on ENGINE (20 fps) | 70-75 % / 58-63 % | 0 in 3 minutes |
| Step 5d1 (the statics unmerged, the screen's code last), track 1 MODAL on ENGINE (21 fps) | 75 % / 63 % | 0 |
| The same, track 1 VA VCF: the crests (25 fps) | 64 % / 46 % | 0 |
| The same, track 1 WAVETABLE: the bowl (23 fps) | 61 % / 48 % | 0 |
| The same, track 1 ADDITIVE: the crystal garden (16 fps, the heaviest to draw) | 71 % / 62 % | 0 |
| The same, track 1 CHIPTUNE: the platforms (27 fps) | 47 % / 47 % | 0 |
| Step 5d2, the same worst case, track 1 CHORDS: the choir (29 fps) | 67 % / 49 % | 0 |
| The same, track 1 STRING: the tightrope walker (25 fps) | 69 % / 53 % | 0 |
| The same, track 1 NOISE: the dancefloor (23 fps) | 70 % / 54 % | 0 |
| The same, track 1 SWARM: the dancefloor (25 fps) | 68 % / 49 % | 0 |
| The same, but track 1 MODAL and track 2 PHASE DIST: the crests over a heavier render (14 fps) | 79 % / 67 % | 0 |
| Step 5e, the worst case (MODAL, 6-OP A) on HOME's tracks page (17 fps), three 45 s windows | 74-79 % / 57-63 % | 2, 4, 2 |
| The same session, the ENV page (no scene), 45 s | 81 % / 57 % | 1 |
| Step 5f, the same worst case on the ENV FILTER page: the harmonics (20 fps), two 45 s windows | 74 % / 65 % | 0 |
| Step 5g, the same worst case on GLO's TEMPO page: the flat bar (27 fps), 45 s | 81 % / 58 % | 0 |
| 0.7, probe.py over 30 s, twice: tracks 2 and 3 MODAL POLY 3 on LATTICE and MOONS, a KIT on ATLAS, PHASER on both, sends full, COMP | 86 % / 63 % | 0.2-0.4 a second |
| The unity build at -Oz (fm1.toml unity_opt: 578 148 B to 524 900 B), worst_case.py, probe.py 2 x 60 s; the -Os build just before in the same session: 74 % / 65 % | 76 % / 66 % | 0 |
| CIPHER (image 530 596 B), worst_case.py, probe.py 2 x 60 s | 76 % / 66 % | 0 |
| The same, track 3 on CIPHER (CREST, one note a step): 7 voices wanted for 6, 10.7 stolen/s | 80 % / 61 % | 0, then 0.1/s |
| The same, track 3 on FLEET T OUT 2 instead (a note every step): the overload is the third track's, not CIPHER's | 78 % / 62 % | 2.0/s |
| Backup and restore over USB (image 534 836 B, the render's code 38 B further), worst_case.py, probe.py 2 x 60 s; a backup taken while playing, 20 s | 76 % / 66 % | 0 |
| ATLAS's LEN (image 535 004 B, the render's code 8 B further), worst_case.py, probe.py 2 x 60 s | 76 % / 66 % | 0 |
| COND FILL and UNDO (image 535 068 B), worst_case.py, probe.py 2 x 60 s | 76 % / 66 % | 0 |
| Four projects (image 535 452 B, a 53-sector store pool), worst_case.py, probe.py 2 x 60 s | 76 % / 66 % | 0 |
| LFO 2 (image 535 508 B, 64-bit lock mask), worst_case.py, probe.py 2 x 60 s: LFO 2 off / on (DEPTH 60) on tracks 1 and 2 | 76 % / 66 %, 77 % / 67 % | 0 |
| 0.10's batch (image 544 172 B: loops from PLAY, PRINT, KIT pad locks, ENV DEST, LFO on PAN and INSERT, FILTER and TAPE inserts...), worst_case.py on a new project, probe.py 2 x 60 s | 77 % / 67 % | 0 |
| Lot 3 and a pad's level by velocity (image 557 100 B), worst_case.py on a new project, probe.py 2 x 60 s; then track 3 a KIT on ATLAS (7 voices wanted for 6: 8.6 stolen/s), 2 x 60 s | 78 % / 67 %; 81 % / 62 % | 0 |
| The same, all four tracks muted (what is not the voices: the sequencer, the mix, the effects, the tails) | 24-27 % / 9-11 % | 0 |
| The same, tracks 1 and 2 with ENV DEST on PITCH, LFO on PAN (DEPTH 60), LFO 2 on INSERT (DEPTH 60), 2 x 60 s | 78 % / 67 % | 0 |
| The same, and FILTER (track 1) and TAPE (track 2, WOW, FLUTTER, DRIVE at 124) in place of the two PHASER, 2 x 60 s | 79 % / 67 % | 0 |
| `ram_layout = "packed"` (the same image, 557 100 B; .data, .bss and the pool moved in the SRAM, 31.6 KB free), worst_case.py on a new project, probe.py 2 x 60 s | 78 % / 67 % | 0 |
| A KIT's hit takes only its own pads from its number on (image 557 100 B), the author's project (LATTICE POLY 3, two mono synths, a KIT on ATLAS), probe.py 2 x 30 s | 63-64 % / 53 % (stolen 2.0/s, was 2.5) | 0 |
| Spike, not kept: 7 voices (packed layout, the 7th on core 2): the author's project | 66 % / 61 % (stolen 0.7/s, no cut) | 0 |
| The same spike, worst_case.py: while 7 voices sound (release tails), then at 6 (core 1 gets more of them) | 86 % / 69 %, then 86 % / 59 % | 2.0/s, then 0 |
| JUKEBOX (image 571 012 B), worst_case.py on a new project, then track 3 a KIT: on ATLAS (7.1 stolen/s), 60 s | 81 % / 62 % | 0 |
| The same, track 3 on JUKEBOX: BREAKS groove 8, CHAOS 64 (16 stolen/s); groove 1, CHAOS 0 (13.2 stolen/s); that groove PRINTed into STEP (13.7 stolen/s), 60 s each | 80 % / 60 %; 80 % / 61 %; 81 % / 60 % | 2.2/s; 0.7/s; 1.9/s |
| FOLLOW (image 575 172 B), worst_case.py on a new project, then track 3 a synth on ATLAS following track 1, probe.py 2 x 60 s | 82 % / 63 % (stolen 3.1/s) | 0 |
| Track punch-ins (image 575 284 B), worst_case.py on a new project, then SWEEP and DOWNSAMPLE latched on each of the four tracks (TRACK), probe.py 2 x 60 s. As first built, every track computing them: 97 % / 68 %, 87 lost/s (one track 83 %, 0.4/s; the same two on the mix 85 %, 4.2/s). Then a silent track's skipped after a block, no fade computed while held, SWEEP's cutoff every 64 frames | 82 % / 67 % | 0 |
| RHYTHM step functions (image 575 428 B), worst_case.py on a new project, then PULSE 3 on step 1, HOLD 2 on step 3 and JUMP RND on step 4 of the track shown, set while stopped, probe.py 2 x 60 s; the same case without them 80 % / 67 % | 80 % / 67 % | 0 |
| PITCH step functions (image 579 652 B), worst_case.py on a new project, then on the track shown RAMP UP 3/1OCT and PULSE 2 on step 1, RANDOM 6/1OCT and TONALITY SNAP100 on step 3, set while stopped, probe.py 2 x 60 s | 80 % / 67 % | 0 |
| BEND and SPARK step functions (image 579 796 B), worst_case.py on a new project, PLAY, then on track 2 each of the 16 steps held in GRID and BEND SPR OUT set, GLO shown, probe.py 2 x 60 s | 81 % / 67 % | 0 |
| The same with PARAM RND and FUNC RND on the 16 steps in place of BEND | 81 % / 67 % | 0 |
| Voices split by cost (image 579 784 B): worst_case.py alone | 80 % / 67 % | 0 |
| The same, then the 16 steps of track 2 held in GRID while stopped, a BEND set and set back to OFF on each, then PLAY (with the voices split by slot: 87 % / 60 %, 0.4-2 lost a second) | 80 % / 67 % | 0 |
| Main ea0dddb, worst_case.py, then track 3 a KIT on JUKEBOX: BREAKS groove 8, CHAOS 64 (18 stolen/s), probe.py 2 x 60 s, three runs | 82 % / 62 % | 1.6-3 a second |
| The tracks' inserts split across the cores (image 579 828 B): the same KIT case, three runs | 79-80 % / 65 % | 0, 0.1, 0.2 a second |
| The same build: worst_case.py alone; then with the steps held while stopped | 79 % / 68-70 % | 0 |
| A kit's ghost note left out rather than steal a voice (image 549 108 B): the KIT case, three runs (13.7-14.3 stolen/s, was ~19) | 78-79 % / 66 % | 0 |
| The same build, worst_case.py alone | 78 % / 70 % | 0 |
| The same build, the steps held while stopped (runz) | 78 % / 70 % | 0 |
| A waiting ghost left out too; the cores share only the costly punch-ins (image 549 108 B): the KIT case, three runs, 2 x 60 s each | 78-79 % / 65-66 % | 0 in five windows, 0.1/s in one |
| Spike, not kept: the last voice of the split cut in time, its first part on core 2 (core 1's cost weighted 5/4): the KIT case 79-80 % / 66-67 %, 0.6-0.8 lost/s; weighted 1: 84 % / 62 %, 1.3 lost/s | | |
| Spikes, not kept: the reverb on core 2 with the tracks' inserts (after the voices): the KIT case 80 % / 66 %, 0.6-0.7 lost/s; core 1 given a 15-point head start in the voices' split: 72 % / 71 %, 33 lost/s (its effects run after the wait, not beside it); the reverb counted in the split: the KIT case 0.9 lost/s but worst_case.py alone 88 % / 61 %, 0.2 lost/s | | |

The voices split between the cores by their engines' cost (audio.c MODEL_COST: % of a block per voice on one core,
measured before the voice's filter and LFOs: ORATOR 5, ARCADE 6, PRISM 8, SWEEP and PIPE 11, BASS DRUM 12, HEX, MOON,
CROWD and HI-HAT 13, the others 14-16, FACETS 20, CHLADNI 21), the costliest first,
each to the core with less so far, core 2 on a tie: core 1 also has the rest of the block (the sequencer, the effects,
the mix). Split by slot (0-2 core 1, 3-5 core 2), the split was the one the first notes made, as an engine stays on its
slot: worst_case.py's MODAL and 6-OP voices measured 56 % on core 1 and 58 % + 6 % of reverb on core 2 (0 lost), or,
after notes played in another order, 63 % and 51 % + 6 % (lost blocks). A voice costs more as the first one core 1
renders (18 % for a 6-OP A, 14-15 % otherwise; 25 % for a MODAL, 22-23 %).

One Plaits voice costs 5 to 11 % of a core for the light models, 12 to 16 % for the common ones and 20 to 21 % for
ADDITIVE and MODAL; the cost is linear in voices and the second core halves the wall time. The generators run once
per step, not per block: their cost does not show on the CPU page. A third track's kit playing a dense groove on top of the worst case
holds with the tracks' inserts split across the cores and its ghost notes left out when they would steal a voice.

The screen is drawn by the main loop, outside the cores' figures, which measure the render only: the CPU page's
SCENE FPS shows what a scene gets (30 at most), measured over the last second spent on one.

The EFFECTS row is the effects' share of core 1; the reverb runs on core 2, within its figure. On the device, libm
calls (expf, powf, even fmaxf and fminf) cost far more than on a PC: a PC run underestimated the effects about tenfold.
The per-voice and per-sample code uses fastmath.h, and a filter left open (LP, CUTOFF 127, RES 0) is not computed.

Where the audio code sits in the XIP flash changes its cost through the caches (8 ways of 4 KiB): 12 KB of inert code
added in front of 5b's DSP raised the render from 63 % to 78 % of core 1. So the audio's code keeps a fixed place
(fm1.toml o2_first, patches/fm1-base-layout.patch): the DSP linked first and its tables from a 4 KiB boundary, then the
platform's and the render's code, the screen's code last (app.h APP_LATE, app_ui.c): adding scenes no longer moves it.
A 512-byte pad in front of the DSP changes nothing (MODAL x 6 with a KIT and the effects, probe.py: 86 % / 63 % with or
without): the spread from one session to the next (68-83 % of core 1 on the same build) is the measurement's. A change
to the DSP's or the platform's code moves the audio code: measure it.

Clang emits a function where it is first named, callees included: a screen function called from app.c or from the
platform lands before the platform's code and moves the audio interrupt with it (the boot splash's first version moved
it by 1.2 KB). The render's side reaches the screen only through a pointer the screen's side sets (app.h boot_step).

The unity build's statics are not merged (fm1.toml unity_cflags = -mllvm -enable-global-merge=false): LLVM merged them
into blocks, and a static added to the screen's code changed how the platform's and the render's code reached theirs,
moving them by tens of bytes.

The firmware's CPU probe gives the readings without the screen: tools/device/probe.py SECS prints both cores'
load, LOST BLOCKS, the voices stolen and the held notes of another track cut per second, the voices sounding, the mutes and each track's model, source and
poly (`--mutes MASK` sets the mutes first). The probe (app_ui.c cpu_probe) sends them as CCs on channel 16 only while
a screen reader listens, which probe.py's HELLO makes it do: a DAW gets nothing otherwise. The mirror test build below
no longer fits the RAM. A setup sent with fm1_remote.py can lose a turn: check it in probe.py's tracks line.

Since 5d1 the setup is tools/device/worst_case.py, the readings tools/device/measure.sh (a mirror test build, the CPU
page captured over USB). These figures come from a test build with the screen mirror (FM1B_MIRROR=1 FM1B_POOL_SPARE=0 ./build.sh), the setup
played and the CPU page read over USB (base/tools/fm1_remote.py, fm1_mirror.py).

The worst case runs at the edge: from one session to the next its render takes 74 to 81 % of core 1, and at the top of
that range it loses a block now and then, whatever the page shows (step 5e: one on the ENV page, with no scene). The
scenes' cost is the main loop's, not the render's; the margin would come from the render's hot loops in RAM.

