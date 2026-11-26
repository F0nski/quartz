#!/usr/bin/env python3
"""presets_audition.py FAMILY: play each model of a family through the host simulator, its default sound then each of
its factory presets (EDIT held + a white key), and measure them: RMS, the loudest 100 ms of a single note (its RMS) and its ratio to the
model's default sound's (how loud a note lands, whatever its length), the peak,
and the share of energy by octave band (quartz-sound-probe's bands). Writes app/build/presets/FAMILY.wav (every sound in
turn, 0.3 s apart) to listen to on a computer.

FAMILY: analog fm tables spectral chords voice noise physical drums (drums: the three drums and the KIT).
Needs ./build.sh --host first, and numpy."""
import os
import subprocess
import sys
import wave

import numpy as np

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
# Plaits' model numbers, in MODEL_ORDER (ui.c): PRESET turns through them in this order
MODEL_ORDER = [8, 0, 1, 9, 10, 2, 3, 4, 13, 5, 12, 11, 14, 6, 7, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24]
MODEL_NAME = ["SWEEP", "KINK", "HEX A", "HEX B", "HEX C", "BOWL", "ENSEMBLE", "ARCADE", "CREST", "PRISM", "MOON",
              "POLLEN", "FACETS", "PIPE", "CHORALE", "ORATOR", "CROWD", "STATIC", "GLITTER", "WIRE", "CHLADNI",
              "BASS DRUM", "SNARE", "HI-HAT", "KIT"]
FAMILY = {"analog": [8, 0, 1, 9], "fm": [10, 2, 3, 4], "tables": [13, 5], "spectral": [12, 11],
          "chords": [14, 6, 7], "voice": [15], "noise": [16, 17, 18], "physical": [19, 20], "drums": [21, 22, 23, 24]}
M_KIT = 24
BANDS = [150, 300, 600, 1200, 2400, 4800, 9600]


def filled_cases(model):
    """the cases seq.c's PRESETS fills for a model: its row's PRE( entries, counted (a row starts with its model's
    comment, at the start of a line)"""
    src = open(os.path.join(ROOT, "app", "seq.c")).read()
    table = src[src.index("PRESETS[M_KIT + 1][PRESET_N] = {"):src.index("const q_preset *preset_get")]
    rows = table.split("\n    /* ")[1:]
    return rows[model].count("PRE(") + rows[model].count("PRE_KIT(")


def phrase(model):
    """the same notes for every sound: a low C held, a C major chord held, a high note four times; a kit: its pads"""
    if model == M_KIT:
        return [f"tapkey w{p}\nwait 250" for p in range(16)] + ["wait 1000"]
    return ["tap OCT-", "key 7 down", "wait 1000", "key 7 up", "wait 400", "tap OCT+",
            "key 7 down", "key 11 down", "key 14 down", "wait 1000", "key 7 up", "key 11 up", "key 14 up", "wait 400",
            *["key 14 down\nwait 150\nkey 14 up\nwait 150"] * 4, "wait 1200"]


def script(models, out):
    lines, rank, takes = ["wait 600", "tap EDIT"], 0, []
    for m in models:
        lines.append(f"spin PRESET {MODEL_ORDER.index(m) - rank}")
        rank = MODEL_ORDER.index(m)
        # the model's default sound: SOUND INIT (SEQ held, black key 8 twice)
        lines += ["press SEQ", "tapkey b7", "tapkey b7", "release SEQ", "tap EDIT"]
        for case in [None] + list(range(filled_cases(m))):
            if case is not None:
                lines += ["press EDIT", f"tapkey w{case}", "release EDIT"]
            f = f"{m}_{'def' if case is None else case + 1}.wav"   # (the simulator writes it in its output directory)
            takes.append((m, case, os.path.join(out, f)))
            lines += [f"wav {f}", *phrase(m), "wavstop"]
    return "\n".join(lines) + "\n", takes


def read(f):
    with wave.open(f) as w:
        a = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).reshape(-1, w.getnchannels())
        return a.astype(np.float32).mean(axis=1) / 32768.0, w.getframerate()


def bands(x, sr):
    p = np.abs(np.fft.rfft(x)) ** 2
    f = np.fft.rfftfreq(len(x), 1.0 / sr)
    edges = [0] + BANDS + [sr]
    e = [p[(f >= lo) & (f < hi)].sum() for lo, hi in zip(edges, edges[1:])]
    return [100.0 * v / max(sum(e), 1e-20) for v in e]


def main():
    if len(sys.argv) != 2 or sys.argv[1] not in FAMILY:
        sys.exit(__doc__)
    fam = sys.argv[1]
    out = os.path.join(ROOT, "app", "build", "presets", fam)
    os.makedirs(out, exist_ok=True)
    text, takes = script(FAMILY[fam], out)
    path = os.path.join(out, "audition.txt")
    open(path, "w").write(text)
    subprocess.run([os.path.join(ROOT, "app", "build", "host", "quartz_host"), path, out], check=True,
                   stdout=subprocess.DEVNULL)
    print(f"{'model':10} {'case':10} {'rms':>6} {'loud':>6} {'x def':>6} {'peak':>5}  " +
          " ".join(f"{b:>5}" for b in ["<150", "<300", "<600", "<1k2", "<2k4", "<4k8", "<9k6", ">9k6"]))
    all_audio, sr, ref = [], 44100, {}
    for m, case, f in takes:
        x, sr = read(f)
        rms = float(np.sqrt(np.mean(x ** 2)))
        n = int(0.1 * sr)
        y = x if m == M_KIT else np.concatenate([x[:int(1.3 * sr)], x[int(3.0 * sr):]])   # single notes: not the chord,
        loud = float(np.sqrt((y[:len(y) // n * n].reshape(-1, n) ** 2).mean(axis=1).max()))   # which POLY 1 plays as one
        if case is None:
            ref[m] = loud
        name = "DEF" if case is None else f"{case + 1}"
        print(f"{MODEL_NAME[m]:10} {name:10} {rms:6.3f} {loud:6.3f} {loud / max(ref[m], 1e-9):6.2f} {np.abs(x).max():5.2f}  " +
              " ".join(f"{b:5.1f}" for b in bands(x, sr)))
        all_audio += [x, np.zeros(int(0.3 * sr), np.float32)]
    y = np.concatenate(all_audio)
    y = (y * (0.9 / max(np.abs(y).max(), 1e-9)) * 32767).astype(np.int16)   # the whole family raised alike: levels kept
    wav = os.path.normpath(os.path.join(ROOT, "app", "build", "presets", f"{fam}.wav"))
    with wave.open(wav, "w") as w:
        w.setnchannels(1), w.setsampwidth(2), w.setframerate(sr), w.writeframes(y.tobytes())
    print(wav)


if __name__ == "__main__":
    main()
