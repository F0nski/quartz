#!/usr/bin/env python3
"""jukebox_audition.py [STYLE...]: play JUKEBOX's grooves through the host simulator, on the default KIT, at each
style's tempo: its 8 grooves (VARIATION on each notch, 2 bars each) then its fill (FILL held, 1 bar). Prints per
groove its RMS and the share of energy below 150 Hz, 150 Hz - 2.4 kHz and above (kick, body, hats). Writes
app/build/jukebox/STYLE.wav (raised to a peak of 0.9) to listen to on a computer. No STYLE: all 14.

Needs ./build.sh --host first, and numpy."""
import os
import subprocess
import sys
import wave

import numpy as np

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
STYLES = ["HOUSE", "TECHNO", "BREAKS", "HIP-HOP", "TRAP", "AFRO", "LATIN", "DUB", "DRUM&BASS", "2-STEP", "DISCO",
          "FUNK", "ROCK", "ELECTRO"]
TEMPO = {"HOUSE": 124, "TECHNO": 130, "BREAKS": 100, "HIP-HOP": 90, "TRAP": 140, "AFRO": 118, "LATIN": 100, "DUB": 75,
         "DRUM&BASS": 172, "2-STEP": 132, "DISCO": 118, "FUNK": 104, "ROCK": 110, "ELECTRO": 120}
M_KIT_RANK = 24     # the KIT's place in PRESET's model order


def script(style, wav):
    """returns the script, and each take's start and length in ms from the WAV's start"""
    bar = 4 * 60000 / TEMPO[style]
    i = STYLES.index(style)
    lines = ["wait 600", "tap EDIT", "spin PRESET -30", f"spin PRESET {M_KIT_RANK}", "tap GLO",
             f"spin K1 {TEMPO[style] - 120}", "tap SEQ", "spin K4 10", f"spin K2 {i}", "turn SELECT 1",
             "spin K3 -10",       # FILL OFF: only the one held
             "turn SELECT -1", "tap REC", "tapkey b0", "tap PLAY", "wait 50", f"wav {wav}"]
    takes, t = [], 0.0
    for k in range(8):
        if k:
            lines.append(f"tapkey b{k}")
        lines.append(f"wait {round(2 * bar)}")
        takes.append((f"{k + 1}/8", t, 2 * bar))
        t += 2 * bar
    lines += ["tapkey b0", "press FX", "key 1 down", f"wait {round(bar)}", "key 1 up", "release FX"]
    takes.append(("FILL", t, bar))
    lines += [f"wait {round(bar)}", "wavstop", "tap PLAY"]
    return "\n".join(lines) + "\n", takes


def read(f):
    with wave.open(f) as w:
        a = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).reshape(-1, w.getnchannels())
        return a.astype(np.float32).mean(axis=1) / 32768.0, w.getframerate()


def bands(x, sr):
    p = np.abs(np.fft.rfft(x)) ** 2
    f = np.fft.rfftfreq(len(x), 1.0 / sr)
    e = [p[f < 150].sum(), p[(f >= 150) & (f < 2400)].sum(), p[f >= 2400].sum()]
    return [100.0 * v / max(sum(e), 1e-20) for v in e]


def main():
    styles = sys.argv[1:] or STYLES
    bad = [s for s in styles if s not in STYLES]
    if bad:
        sys.exit(__doc__)
    out = os.path.join(ROOT, "app", "build", "jukebox")
    os.makedirs(out, exist_ok=True)
    print(f"{'style':10} {'take':5} {'rms':>6}  {'low':>5} {'mid':>5} {'high':>5}")
    for s in styles:
        name = s.replace("&", "N")
        text, takes = script(s, f"{name}.wav")    # (the simulator writes it in its output directory)
        path = os.path.join(out, f"{name}.txt")
        open(path, "w").write(text)
        subprocess.run([os.path.join(ROOT, "app", "build", "host", "quartz_host"), path, out], check=True,
                       stdout=subprocess.DEVNULL)
        x, sr = read(os.path.join(out, f"{name}.wav"))
        for take, t0, ms in takes:
            y = x[int(t0 * sr / 1000):int((t0 + ms) * sr / 1000)]
            rms = float(np.sqrt(np.mean(y ** 2))) if len(y) else 0.0
            print(f"{s:10} {take:5} {rms:6.3f}  " + " ".join(f"{b:5.1f}" for b in bands(y, sr)))
        y = (x * (0.9 / max(np.abs(x).max(), 1e-9)) * 32767).astype(np.int16)   # raised to a peak of 0.9, mono
        with wave.open(os.path.join(out, f"{name}.wav"), "w") as w:
            w.setnchannels(1), w.setsampwidth(2), w.setframerate(sr), w.writeframes(y.tobytes())
        print(os.path.normpath(os.path.join(out, f"{name}.wav")))


if __name__ == "__main__":
    main()
