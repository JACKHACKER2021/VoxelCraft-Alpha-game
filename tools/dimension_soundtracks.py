#!/usr/bin/env python3
"""Four new, original pieces for the dimensions of VoxelCraft, composed and
synthesised here with numpy (no samples, nothing from other games). Each one has
its own melody, harmony, key, metre and instruments:

  cornerstone      "Žhavé kameny"    D harmonic minor, 3/4, 66 BPM: stone marimba ostinato, horn, thuds
  crimson_void     "Oko prázdnoty"   E Phrygian clusters, 54 BPM: glass motif, heartbeat that speeds up
  celestial_reach  "Nad oblaky"      G Lydian waltz, 96 BPM: rising arpeggios, choir, key change up
  caves            "Hlubiny"         F# minor, 50 BPM: sparse piano, music box, drips, echo

    python3 tools/dimension_soundtracks.py [name ...]  ->  assets_src/music/<name>.mp3
"""
import os
import re
import subprocess
import sys
import wave

import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sandbox_soundtrack import SR, OUT, Mix, env, hz, piano, bell, pad, bass, reverb  # noqa: E402

rng = np.random.default_rng(31)


# ------------------------------------------------------- new instruments ---

def horn(m, dur, vel):
    """Low brass-like lead: band-limited saw that opens up slowly."""
    f = hz(m)
    n = int((dur + 0.8) * SR)
    t = np.arange(n) / SR
    bright = 1 - np.exp(-t / 0.25)
    out = np.zeros(n)
    for k in range(1, 10):
        if f * k > 6000:
            break
        out += np.sin(2 * np.pi * f * k * t) / k * (bright ** (k * 0.5))
    out *= 1 + 0.04 * np.sin(2 * np.pi * 5.0 * t) * np.minimum(1, t / 0.6)  # vibrato swell
    return out * env(n, 0.08, 0.5) * vel * 0.13


def lava_pad(m, dur, vel):
    """Dark pad with a slow, uneven tremolo like bubbling lava."""
    p = pad(m, dur, vel)
    t = np.arange(len(p)) / SR
    trem = 1 + 0.25 * np.sin(2 * np.pi * 0.7 * t + 0.6 * np.sin(2 * np.pi * 0.13 * t))
    return p * trem


def thud(vel):
    """Deep stone thud (a soft tom/timpani)."""
    n = int(1.4 * SR)
    t = np.arange(n) / SR
    f = 46 + 40 * np.exp(-t / 0.05)
    ph = 2 * np.pi * np.cumsum(f) / SR
    out = np.sin(ph) * np.exp(-t / 0.35)
    out += rng.standard_normal(n) * np.exp(-t / 0.015) * 0.08
    return out * vel * 0.55


def glass(m, dur, vel):
    """Detuned, wobbling glass bell for the Crimson Void."""
    f = hz(m)
    n = int((dur + 3.0) * SR)
    t = np.arange(n) / SR
    wob = 1 + 0.004 * np.sin(2 * np.pi * 0.8 * t)
    out = np.zeros(n)
    for ratio, a, d in ((1.0, 1.0, 2.0), (2.76, 0.5, 0.9), (5.4, 0.25, 0.4), (1.012, 0.7, 2.0)):
        out += a * np.sin(2 * np.pi * f * ratio * wob * t) * np.exp(-t / d)
    return out * env(n, 0.004, 0.6) * vel * 0.10


def swell(m, dur, vel):
    """Reversed-sounding swell: grows and cuts off."""
    p = pad(m, dur, 1.0)[: int(dur * SR)]
    shape = np.linspace(0, 1, len(p)) ** 3
    shape[-int(0.05 * SR):] *= np.linspace(1, 0, int(0.05 * SR))
    return p * shape * vel * 1.6


def heartbeat(vel):
    n = int(1.0 * SR)
    t = np.arange(n) / SR
    beat = lambda d: np.where(t >= d, np.sin(2 * np.pi * 52 * (t - d)) * np.exp(-np.maximum(t - d, 0) / 0.09), 0)
    return (beat(0.0) + 0.7 * beat(0.26)) * vel * 0.5


def choir(m, dur, vel):
    """Soft 'aah' choir: harmonics weighted by vowel formants."""
    f = hz(m)
    n = int((dur + 1.8) * SR)
    t = np.arange(n) / SR
    out = np.zeros(n)
    formants = ((800, 1.0, 120), (1150, 0.5, 140), (2900, 0.12, 200))
    for voice, det in enumerate((-0.08, 0.0, 0.09)):
        ff = f * 2 ** (det / 12)
        vib = 1 + 0.005 * np.sin(2 * np.pi * (4.8 + voice * 0.3) * t)
        ph = 2 * np.pi * ff * np.cumsum(vib) / SR
        for k in range(1, 30):
            fk = ff * k
            if fk > 5000:
                break
            g = sum(a * np.exp(-((fk - fc) / bw) ** 2 / 2) for fc, a, bw in formants) + 0.02 / k
            out += g * np.sin(k * ph)
    return out * env(n, 0.9, 1.4) * vel * 0.05


def shimmer(m, dur, vel):
    """Tiny high sparkle."""
    f = hz(m)
    n = int((dur + 1.5) * SR)
    t = np.arange(n) / SR
    out = np.sin(2 * np.pi * f * t) + 0.3 * np.sin(2 * np.pi * f * 4 * t) * np.exp(-t / 0.2)
    return out * env(n, 0.002, 0.3, decay=0.7) * vel * 0.09


def drip(vel):
    """A drop of water: a short sine falling... then rising in pitch."""
    n = int(0.25 * SR)
    t = np.arange(n) / SR
    f0 = rng.uniform(1100, 1900)
    f = f0 * (1 + 0.8 * (1 - np.exp(-t / 0.02)))
    ph = 2 * np.pi * np.cumsum(f) / SR
    return np.sin(ph) * env(n, 0.001, 0.05, decay=0.04) * vel * 0.18


def drone(m, seconds, vel):
    f = hz(m)
    n = int(seconds * SR)
    t = np.arange(n) / SR
    out = np.sin(2 * np.pi * f * t) + 0.5 * np.sin(2 * np.pi * f * 1.5 * t + 0.3 * np.sin(2 * np.pi * 0.05 * t))
    out += 0.3 * np.sin(2 * np.pi * f * 2.003 * t)
    out *= 0.75 + 0.25 * np.sin(2 * np.pi * 0.07 * t)
    return out * env(n, 4.0, 4.0) * vel * 0.10


def noise_wind(seconds, vel, cutoff=300):
    """Soft wind: noise low-passed in the frequency domain, slowly breathing."""
    n = int(seconds * SR)
    spec = np.fft.rfft(rng.standard_normal(n))
    f = np.fft.rfftfreq(n, 1 / SR)
    spec *= 1 / (1 + (f / cutoff) ** 2)
    y = np.fft.irfft(spec, n)
    t = np.arange(n) / SR
    y *= 0.6 + 0.4 * np.sin(2 * np.pi * 0.06 * t)
    return y / (np.abs(y).max() + 1e-9) * env(n, 3.0, 3.0) * vel * 0.05


def marimba(m, dur, vel):
    """Stone marimba: wooden/stony bar with a quick bright overtone."""
    f = hz(m)
    n = int((dur + 1.0) * SR)
    t = np.arange(n) / SR
    out = np.sin(2 * np.pi * f * t) * np.exp(-t / 0.55)
    out += 0.35 * np.sin(2 * np.pi * f * 3.93 * t) * np.exp(-t / 0.08)
    out += 0.12 * np.sin(2 * np.pi * f * 9.8 * t) * np.exp(-t / 0.02)
    return out * env(n, 0.002, 0.2) * vel * 0.22


def music_box(m, dur, vel):
    f = hz(m)
    n = int((dur + 2.0) * SR)
    t = np.arange(n) / SR
    out = np.sin(2 * np.pi * f * t) + 0.4 * np.sin(2 * np.pi * f * 5.04 * t) * np.exp(-t / 0.15)
    return out * env(n, 0.001, 0.5, decay=1.1) * vel * 0.10


# ------------------------------------------------------------------ helpers ---

NOTE = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}


def notes(text):
    """'D5:1 F#5:.5 r:2 | ...' -> list of bars of (beat, length, midi); '|' ends a bar."""
    bars, cur, beat = [], [], 0.0
    for tok in text.split():
        if tok == "|":
            bars.append(cur)
            cur, beat = [], 0.0
            continue
        name, ln = tok.split(":")
        ln = float(ln)
        if name != "r":
            mm = re.fullmatch(r"([A-G])([#b]?)(-?\d)", name)
            midi = 12 * (int(mm.group(3)) + 1) + NOTE[mm.group(1)] + {"#": 1, "b": -1, "": 0}[mm.group(2)]
            cur.append((beat, ln, midi))
        beat += ln
    if cur:
        bars.append(cur)
    return bars


def h(x, a=0.012):
    return x + rng.uniform(-a, a)


class Song:
    def __init__(self, bpm, meter, bars):
        self.beat = 60.0 / bpm
        self.meter = meter
        self.bar = meter * self.beat
        self.seconds = bars * self.bar + 12
        self.mix = Mix(self.seconds)

    def t(self, bar, beat=0.0):
        return bar * self.bar + beat * self.beat

    def add(self, sig, t, pan=0.0):
        self.mix.add(sig, max(0.0, t), pan)

    def melody(self, bar0, bars, inst, vel=1.0, shift=0, pan=0.0, loose=0.012):
        for k, bar in enumerate(bars):
            for bt, ln, m in bar:
                self.add(inst(m + shift, ln * self.beat, h(vel, 0.05)), h(self.t(bar0 + k, bt), loose), pan)


# ------------------------------------------------------------ Cornerstone ---

def cornerstone():
    CH = {"Dm": (38, (53, 57, 62)), "Bb": (34, (53, 58, 62)), "Gm": (43, (55, 58, 62)),
          "A7": (45, (55, 61, 64)), "C": (36, (55, 60, 64)), "F": (41, (57, 60, 65))}
    intro = ["Dm", "Dm", "Bb", "A7"]
    A = ["Dm", "Dm", "Bb", "Bb", "Gm", "Gm", "A7", "A7"]
    B = ["Bb", "C", "F", "A7", "Gm", "Bb", "A7", "A7"]
    outro = ["Dm", "Bb", "A7", "Dm"]
    melA = notes("A4:2 D5:1 | F5:1.5 E5:.5 D5:1 | F5:2 G5:1 | F5:3 | G5:2 Bb5:1 | A5:1.5 G5:.5 F5:1 | E5:2 C#5:1 | A4:3")
    melB = notes("D6:2 C6:1 | C6:1 Bb5:1 G5:1 | A5:3 | C#6:1.5 E6:.5 C#6:1 | D6:2 Bb5:1 | F6:1.5 D6:.5 Bb5:1 | A5:1 G5:1 E5:1 | C#5:3")
    form = [("intro", intro), ("A", A), ("B", B), ("A2", A), ("B", B), ("A2", A), ("outro", outro)]
    s = Song(66, 3, sum(len(c) for _, c in form))
    s.add(drone(26, s.seconds - 8, 0.8), 0)  # low D
    bar = 0
    for sec, chords in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            t0 = s.t(bar)
            last = sec == "outro" and i == len(chords) - 1
            hold = s.bar * (3 if last else 1)
            fade = 1 - 0.15 * i if sec == "outro" else 1
            for k, m in enumerate(v):
                s.add(lava_pad(m - 12, hold, 0.8 * fade), t0, pan=-0.5 + k / 2)
            # the ostinato in eighths (sixteenths in A2)
            pattern = [b + 12, v[0], v[1], v[2], v[1], v[0]]
            steps = 12 if sec == "A2" else 6
            if not last:
                for st in range(steps):
                    m = pattern[st % 6] + (12 if sec == "A2" and st % 2 else 0)
                    s.add(marimba(m, s.beat / 2, h(0.85 if st % 6 == 0 else 0.55, 0.06) * fade),
                          h(t0 + st * s.bar / steps, 0.006), pan=-0.4 + 0.8 * (st % 6) / 5)
            if sec != "intro":
                s.add(bass(b, s.bar * 0.95 if not last else hold, 1.1 * fade), t0)
            # thuds: 1 in intro/outro, 1 + 3 in A/B, every beat in A2
            beats = {"intro": (0,), "outro": (0,), "A": (0, 2), "B": (0, 2), "A2": (0, 1, 2)}[sec]
            for bt in beats:
                s.add(thud(h(0.9 if bt == 0 else 0.5, 0.05) * fade), t0 + bt * s.beat)
            if last:
                s.add(horn(62, s.bar * 2, 0.9), t0 + s.beat)
            bar += 1
    s.melody(4, melA, horn, 1.0, shift=-12, pan=0.1)
    s.melody(12, melB, horn, 0.9, shift=-12, pan=0.1)
    s.melody(12, melB, piano, 0.5, shift=0, pan=0.35)
    s.melody(20, melA, horn, 1.0, shift=-12, pan=0.1)
    s.melody(20, melA, piano, 0.55, shift=12, pan=-0.3)  # countermelody an octave above
    s.melody(28, melB, piano, 0.7, shift=0, pan=0.2)     # second time: piano leads, horn an octave down
    s.melody(28, melB, horn, 0.7, shift=-24, pan=-0.1)
    s.melody(36, melA, horn, 1.0, shift=-12, pan=0.1)
    s.melody(36, melA, marimba, 0.8, shift=12, pan=-0.3)
    return s, "Žhavé kameny", 3.2, 0.42


# ----------------------------------------------------------- Crimson Void ---

def crimson_void():
    CH = {"Em": (40, (52, 55, 57, 59)), "F": (41, (53, 57, 59, 64)), "Bbm": (46, (53, 58, 61, 65))}
    form = [("intro", ["Em", "Em", "F", "Em"]),
            ("A", ["Em", "F", "Em", "F", "Bbm", "Bbm", "F", "Em"]),
            ("B", ["Em", "F", "Em", "F", "Bbm", "F", "Bbm", "F"]),
            ("break", ["Em", "Em"]),
            ("A2", ["Em", "F", "Em", "F"]),
            ("outro", ["Em", "F", "Em", "Em"])]
    motif = notes("E5:1 F5:1 B4:2 | r:1 G5:.5 F5:.5 E5:2")
    up = lambda bars, k: [[(bt, ln, m + k) for bt, ln, m in b] for b in bars]
    inv = lambda bars, axis: [[(bt, ln, 2 * axis - m) for bt, ln, m in b] for b in bars]
    s = Song(54, 4, sum(len(c) for _, c in form))
    s.add(drone(28, s.seconds - 8, 0.9), 0)
    s.add(noise_wind(s.seconds - 8, 1.2, 180), 0)
    bar = 0
    for sec, chords in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            t0 = s.t(bar)
            last = sec == "outro" and i == len(chords) - 1
            hold = s.bar * (2.5 if last else 1)
            fade = 1 - 0.18 * i if sec == "outro" else 1
            for k, m in enumerate(v[:3]):
                s.add(pad(m - 12, hold, 0.65 * fade), t0, pan=-0.6 + 0.6 * k)
            if i % 2 == 1:
                s.add(swell(v[3] + 12, s.bar, 0.7 * fade), t0, pan=0.5 if i % 4 == 1 else -0.5)
            if sec in ("A", "A2"):
                s.add(heartbeat(0.9), t0)
                s.add(heartbeat(0.7), t0 + 2 * s.beat)
                s.add(bass(b, s.bar * 0.9, 0.7), t0)
            if sec == "B":
                # the Crimson Man is coming: the heart beats faster every bar
                beats = 2 + i
                for k in range(beats):
                    s.add(heartbeat(0.6 + 0.05 * i), t0 + k * s.bar / beats)
                for k, m in enumerate(v):
                    s.add(choir(m - 12, s.bar, 0.6), t0, pan=-0.5 + k / 3)
                for _ in range(2 + i // 2):
                    s.add(glass(int(rng.choice(v)) + 24, s.beat, 0.35), t0 + rng.uniform(0, s.bar), pan=rng.uniform(-0.8, 0.8))
            if sec == "break" and i == 1:
                s.add(glass(76, s.bar, 0.6), t0 + s.beat)
            bar += 1
    s.melody(4, motif, glass, 1.0)
    s.melody(4, motif, piano, 0.35, shift=-24)
    s.melody(6, motif, glass, 0.9, shift=12, pan=-0.3)
    s.melody(8, up(motif, 6), glass, 1.0, pan=0.3)          # a tritone higher
    s.melody(10, inv(motif, 76), glass, 0.9, pan=-0.2)      # upside down
    s.melody(10, inv(motif, 76), piano, 0.3, shift=-24)
    s.melody(22, motif, glass, 0.8, shift=-12)
    s.melody(24, up(motif, 6), glass, 0.6, shift=-12, pan=0.4)
    s.melody(28, [motif[0]], glass, 0.5)
    return s, "Oko prázdnoty", 4.5, 0.55


# -------------------------------------------------------- Celestial Reach ---

def celestial_reach():
    CH = {"Gmaj7": (43, (59, 62, 66, 69)), "A/G": (43, (57, 61, 64, 69)), "Em9": (40, (55, 59, 62, 66)),
          "C#11": (36, (55, 59, 64, 66)), "D/F#": (42, (57, 62, 66, 69))}
    A = ["Gmaj7", "A/G", "Em9", "C#11", "Gmaj7", "A/G", "C#11", "D/F#"]
    B = ["Em9", "C#11", "Gmaj7", "D/F#", "Em9", "C#11", "A/G", "A/G"]
    form = [("intro", ["Gmaj7", "A/G", "Gmaj7", "A/G"], 0), ("A", A, 0), ("B", B, 0), ("A", A, 0),
            ("break", ["Em9", "C#11", "Em9", "D/F#"], 0), ("A2", A, 2), ("B2", B, 2), ("A2", A, 2),
            ("outro", ["Gmaj7", "C#11", "Gmaj7", "Gmaj7"], 2)]
    melA = notes("D5:1 G5:1 A5:1 | B5:2 A5:1 | G5:1 F#5:1 E5:1 | F#5:3 | D5:1 G5:1 B5:1 | C#6:2 B5:1 | A5:1 G5:1 E5:1 | D5:3")
    melB = notes("B5:3 | E6:3 | D6:2 B5:1 | A5:3 | B5:2 G5:1 | F#5:3 | E5:1 F#5:1 A5:1 | C#6:3")
    s = Song(96, 3, sum(len(c) for _, c, _ in form))
    s.add(noise_wind(s.seconds - 8, 0.7, 900), 0, pan=0.2)
    bar = 0
    for sec, chords, tr in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            b, v = b + tr, [m + tr for m in v]
            t0 = s.t(bar)
            last = sec == "outro" and i == len(chords) - 1
            hold = s.bar * (4 if last else 1)
            fade = 1 - 0.15 * i if sec == "outro" else 1
            for k, m in enumerate(v):
                s.add(choir(m, hold, (0.55 if sec != "B2" else 0.75) * fade), t0, pan=-0.6 + 0.4 * k)
            if sec not in ("intro", "break"):
                s.add(bass(b + 12, s.bar * 0.9 if not last else hold, 0.45 * fade), t0)
                s.add(piano(b + 24, s.bar, 0.35 * fade), t0)  # waltz: low note on 1, chord on 2 and 3
                for bt in (1, 2):
                    for k, m in enumerate(v[:3]):
                        s.add(piano(m + 12, s.beat * 0.8, h(0.25, 0.04) * fade), h(t0 + bt * s.beat), pan=-0.2 + 0.2 * k)
            # rising arpeggio in eighths, all the way up
            if not last:
                arp = [v[0] + 12, v[1] + 12, v[2] + 12, v[3] + 12, v[1] + 24, v[2] + 24]
                for st in range(6):
                    s.add(shimmer(arp[st], s.beat / 2, h(0.6 if st == 0 else 0.45, 0.06) * fade),
                          s.t(bar, st / 2), pan=-0.7 + 0.28 * st)
            else:
                for k, m in enumerate(v + [v[0] + 12]):
                    s.add(bell(m + 12, s.bar * 2, 0.4), t0 + k * 0.18, pan=-0.5 + 0.2 * k)
            bar += 1
    s.melody(4, melA, bell, 0.9, pan=0.25)
    s.melody(4, melA, piano, 0.5, pan=-0.1)
    s.melody(12, melB, choir, 0.9)
    s.melody(12, melB, bell, 0.6, shift=12, pan=0.3)
    s.melody(20, melA, piano, 0.7, shift=12, pan=0.1)     # second time: piano up high, bells answer
    s.melody(20, melA, bell, 0.45, shift=-12, pan=-0.3)
    s.melody(32, melA, bell, 1.0, shift=2, pan=0.25)      # after the break: one tone higher
    s.melody(32, melA, piano, 0.6, shift=2, pan=-0.1)
    s.melody(40, melB, choir, 1.0, shift=2)
    s.melody(40, melB, bell, 0.8, shift=14, pan=0.3)
    s.melody(48, melA, bell, 1.0, shift=2, pan=0.25)
    s.melody(48, melA, choir, 0.6, shift=2)
    return s, "Nad oblaky", 5.0, 0.55


# ------------------------------------------------------------------ Caves ---

def caves():
    CH = {"F#m9": (30, (57, 61, 64, 68)), "Dmaj7": (38, (54, 57, 61, 62)), "Bm9": (35, (50, 54, 57, 61)),
          "C#sus": (37, (54, 56, 61, 66)), "E6": (40, (56, 59, 61, 64))}
    A = ["F#m9", "Dmaj7", "Bm9", "C#sus", "F#m9", "Dmaj7", "Bm9", "C#sus"]
    form = [("intro", ["F#m9", "F#m9", "Dmaj7", "C#sus"]), ("A", A),
            ("B", ["Dmaj7", "E6", "F#m9", "F#m9", "Bm9", "Dmaj7", "C#sus", "C#sus"]),
            ("A2", A[:4]), ("outro", ["F#m9", "Dmaj7", "C#sus", "F#m9"])]
    mel = notes("C#5:1 r:.5 E5:.5 F#5:2 | r:2 A5:1 G#5:1 | F#5:1.5 E5:.5 D5:2 | C#5:4 | "
                "C#5:1 r:.5 E5:.5 A5:2 | r:1 G#5:1 F#5:1 E5:1 | D5:2 F#5:1 E5:1 | C#5:4")
    box = notes("A5:1 C#6:1 F#6:2 | E6:2 B5:2 | C#6:4 | r:4 | D6:1 C#6:1 B5:2 | A5:2 F#5:2 | G#5:4 | r:4")
    s = Song(50, 4, sum(len(c) for _, c in form))
    s.add(drone(30, s.seconds - 8, 1.0), 0)
    s.add(noise_wind(s.seconds - 8, 0.9, 150), 0)
    bar = 0
    for sec, chords in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            t0 = s.t(bar)
            last = sec == "outro" and i == len(chords) - 1
            hold = s.bar * (2 if last else 1)
            fade = 1 - 0.18 * i if sec == "outro" else 1
            for k, m in enumerate(v[:3]):
                s.add(pad(m - 12, hold, 0.55 * fade), t0, pan=-0.5 + 0.5 * k)
            if sec in ("A", "A2"):
                s.add(bass(b + 12, s.bar * 0.9, 0.7), t0)
                s.add(piano(v[0], s.bar, 0.3), t0 + 2 * s.beat, pan=-0.3)
            if sec == "B":
                for bt in (0, 1.5, 3):  # deep slow pulse
                    s.add(bass(b + 12, s.beat * 1.2, 0.8 if bt == 0 else 0.5), t0 + bt * s.beat)
            if last:
                for k, m in enumerate(v):
                    s.add(piano(m, s.bar * 2, 0.4), t0 + k * 0.25, pan=-0.3 + 0.2 * k)
            for _ in range(int(rng.integers(1, 4))):
                s.add(drip(rng.uniform(0.4, 1.0)), t0 + rng.uniform(0, s.bar), pan=rng.uniform(-0.9, 0.9))
            bar += 1
    s.melody(4, mel, piano, 0.85, pan=0.1)
    s.melody(12, box, music_box, 1.0, pan=0.3)
    s.melody(12, box, piano, 0.3, shift=-12, pan=-0.2)
    s.melody(20, mel[:4], piano, 0.75, pan=0.1)
    s.melody(20, mel[:4], music_box, 0.4, shift=12, pan=-0.3)
    return s, "Hlubiny", 3.8, 0.5


# --------------------------------------------- underground layer 1: stone ---

def stone():
    """'Kamenné chodby': D Dorian, 66 BPM, still warm - the first layer below the grass."""
    CH = {"Dm9": (38, (53, 57, 60, 64)), "G/D": (38, (55, 59, 62, 64)), "Fmaj7": (41, (57, 60, 64, 65)),
          "C": (36, (55, 60, 64, 67)), "Am7": (45, (55, 60, 64, 67)), "Bbmaj7": (34, (53, 57, 62, 65))}
    A = ["Dm9", "G/D", "Dm9", "G/D", "Fmaj7", "C", "Am7", "Dm9"]
    B = ["Bbmaj7", "C", "Am7", "Dm9", "Bbmaj7", "C", "G/D", "G/D"]
    form = [("intro", ["Dm9", "G/D", "Dm9", "G/D"]), ("A", A), ("B", B), ("A2", A), ("B", B), ("A2", A),
            ("outro", ["Dm9", "G/D", "Dm9", "Dm9"])]
    melA = notes("A4:1 D5:1 E5:1.5 F5:.5 | E5:2 D5:1 B4:1 | A4:1 D5:1 F5:1 A5:1 | G5:3 E5:1 | "
                 "F5:1.5 E5:.5 C5:2 | E5:1 G5:1 C6:2 | B5:1 A5:1 G5:1 E5:1 | D5:4")
    melB = notes("F5:2 D5:2 | E5:2 G5:2 | A5:1 G5:1 E5:1 C5:1 | D5:4 | "
                 "F5:1 G5:1 A5:2 | C6:2 G5:2 | B5:1.5 A5:.5 G5:1 E5:1 | F#5:4")
    s = Song(66, 4, sum(len(c) for _, c in form))
    s.add(noise_wind(s.seconds - 8, 0.6, 250), 0)
    bar = 0
    for sec, chords in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            t0 = s.t(bar)
            last = sec == "outro" and i == len(chords) - 1
            hold = s.bar * (2 if last else 1)
            fade = 1 - 0.16 * i if sec == "outro" else 1
            for k, m in enumerate(v[:3]):
                s.add(pad(m - 12, hold, 0.55 * fade), t0, pan=-0.5 + 0.5 * k)
            if sec != "intro" and not last:
                s.add(bass(b, s.bar * 0.9, 0.8 * fade), t0)
            if not last:  # walking marimba in eighths, like steps in a stone corridor
                pat = [b + 12, v[0], v[1], v[2], v[3], v[2], v[1], v[0]]
                for st in range(8):
                    if sec == "intro" and st % 2:
                        continue
                    s.add(marimba(pat[st], s.beat / 2, h(0.7 if st % 4 == 0 else 0.45, 0.06) * fade),
                          h(t0 + st * s.beat / 2, 0.006), pan=-0.4 + 0.1 * st)
            else:
                for k, m in enumerate(v):
                    s.add(piano(m, s.bar * 2, 0.45), t0 + k * 0.15, pan=-0.3 + 0.2 * k)
            if rng.random() < 0.5:
                s.add(drip(rng.uniform(0.3, 0.7)), t0 + rng.uniform(0, s.bar), pan=rng.uniform(-0.8, 0.8))
            bar += 1
    s.melody(4, melA, piano, 0.85, pan=0.1)
    s.melody(12, melB, marimba, 0.9, shift=12, pan=0.3)
    s.melody(12, melB, piano, 0.5, pan=-0.1)
    s.melody(20, melA, piano, 0.85, pan=0.1)
    s.melody(20, melA, music_box, 0.35, shift=12, pan=-0.3)
    s.melody(28, melB, piano, 0.8, pan=0.1)
    s.melody(36, melA, piano, 0.7, pan=0.1)
    return s, "Kamenné chodby", 2.6, 0.4


# ----------------------------------------- underground layer 2: deepstone ---

def deepstone():
    """'Hlubinný kámen': B minor, 56 BPM, heavy and dark - the layer above the caves."""
    CH = {"Bm": (35, (50, 54, 59, 61)), "Gmaj7": (31, (50, 54, 59, 62)), "Em9": (40, (50, 55, 59, 66)),
          "F#sus": (42, (49, 54, 59, 61)), "Cmaj7#11": (36, (52, 55, 59, 66))}
    A = ["Bm", "Gmaj7", "Bm", "Cmaj7#11", "Em9", "Gmaj7", "F#sus", "F#sus"]
    B = ["Em9", "Cmaj7#11", "Bm", "Gmaj7", "Em9", "Cmaj7#11", "F#sus", "Bm"]
    form = [("intro", ["Bm", "Bm", "Gmaj7", "F#sus"]), ("A", A), ("B", B), ("break", ["Bm", "Cmaj7#11", "Bm", "F#sus"]),
            ("A2", A), ("outro", ["Bm", "Gmaj7", "F#sus", "Bm"])]
    mel = notes("F#4:2 B4:1 C#5:1 | D5:3 r:1 | C#5:1 B4:1 A4:1 G4:1 | F#4:2 G4:2 | "
                "B4:1.5 C#5:.5 D5:2 | E5:2 D5:1 B4:1 | C#5:4 | A#4:4")
    melB = notes("G5:3 F#5:1 | E5:4 | F#5:2 D5:2 | B4:4 | G5:2 A5:2 | B5:3 A5:1 | F#5:4 | r:4")
    s = Song(56, 4, sum(len(c) for _, c in form))
    s.add(drone(23, s.seconds - 8, 1.0), 0)          # low B
    s.add(noise_wind(s.seconds - 8, 0.8, 120), 0)
    bar = 0
    for sec, chords in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            t0 = s.t(bar)
            last = sec == "outro" and i == len(chords) - 1
            hold = s.bar * (2.5 if last else 1)
            fade = 1 - 0.18 * i if sec == "outro" else 1
            for k, m in enumerate(v):
                s.add(pad(m - 12, hold, 0.6 * fade), t0, pan=-0.6 + 0.4 * k)
            if sec in ("A", "B", "A2"):
                s.add(bass(b, s.bar * 0.95, 1.0), t0)
                s.add(thud(0.7), t0)
                s.add(thud(0.4), t0 + 2.5 * s.beat)
                for st in (1, 3, 5, 7):   # slow pulse of piano low notes
                    s.add(piano(v[st % 4] - 12, s.beat * 0.8, h(0.3, 0.05)), h(t0 + st * s.beat / 2), pan=-0.2 + 0.1 * st)
            if sec in ("intro", "break"):
                s.add(thud(0.5), t0)
                if i % 2:
                    s.add(swell(v[3], s.bar, 0.5), t0, pan=0.4)
            if last:
                s.add(horn(47, s.bar * 2, 0.8), t0 + s.beat)
            if rng.random() < 0.35:
                s.add(drip(rng.uniform(0.2, 0.5)), t0 + rng.uniform(0, s.bar), pan=rng.uniform(-0.9, 0.9))
            bar += 1
    s.melody(4, mel, horn, 1.0, pan=0.1)
    s.melody(12, melB, horn, 0.9, shift=-12, pan=0.0)
    s.melody(12, melB, piano, 0.55, pan=0.3)
    s.melody(24, mel, horn, 1.0, pan=0.1)
    s.melody(24, mel, piano, 0.4, shift=12, pan=-0.3)
    return s, "Hlubinný kámen", 4.0, 0.5


# -------------------------------------------------------- more instruments ---

def guitar(m, dur, vel, bright=0.5):
    """Plucked string (Karplus-Strong): an acoustic guitar or, brighter, an oud."""
    f = hz(m)
    n = int((dur + 1.2) * SR)
    p = max(2, int(round(SR / f)))
    buf = rng.uniform(-1, 1, p)
    k = max(1, int(6 - 5 * bright))
    buf = np.convolve(buf, np.ones(k) / k, mode="same")
    reps = n // p + 2
    out = np.empty(reps * p)
    for r in range(reps):  # one whole period at a time (fast), averaging = string damping
        out[r * p:(r + 1) * p] = buf
        buf = 0.497 * (buf + np.roll(buf, -1)) * (1 + 0.002 * bright)
    out = out[:n]
    return out / (np.abs(out).max() + 1e-9) * env(n, 0.002, 0.3) * vel * 0.2


def flute(m, dur, vel):
    f = hz(m)
    n = int((dur + 0.3) * SR)
    t = np.arange(n) / SR
    vib = 1 + 0.006 * np.sin(2 * np.pi * 5.2 * t) * np.minimum(1, t / 0.4)
    ph = 2 * np.pi * f * np.cumsum(vib) / SR
    tone_ = np.sin(ph) + 0.18 * np.sin(2 * ph) + 0.06 * np.sin(3 * ph)
    breath = np.convolve(rng.standard_normal(n), np.ones(8) / 8, mode="same") * 0.12
    return (tone_ + breath) * env(n, 0.06, 0.25) * vel * 0.13


def reed(m, dur, vel):
    """A nasal reed (like a shawm/ney mix): odd harmonics, wide slow vibrato."""
    f = hz(m)
    n = int((dur + 0.3) * SR)
    t = np.arange(n) / SR
    vib = 1 + 0.009 * np.sin(2 * np.pi * 5.8 * t) * np.minimum(1, t / 0.3)
    ph = 2 * np.pi * f * np.cumsum(vib) / SR
    out = sum(a * np.sin(k * ph) for k, a in ((1, 1.0), (2, 0.3), (3, 0.6), (4, 0.15), (5, 0.35), (7, 0.2), (9, 0.1)))
    return out * env(n, 0.04, 0.2) * vel * 0.09


def hand_drum(kind, vel):
    """'doum' (deep centre hit), 'tek' (sharp rim), 'ka' (soft rim)."""
    if kind == "doum":
        n = int(0.5 * SR)
        t = np.arange(n) / SR
        f = 80 + 50 * np.exp(-t / 0.02)
        return np.sin(2 * np.pi * np.cumsum(f) / SR) * np.exp(-t / 0.15) * vel * 0.5
    n = int(0.12 * SR)
    t = np.arange(n) / SR
    x = rng.standard_normal(n)
    x = x - np.convolve(x, np.ones(6) / 6, mode="same")  # crisp
    ring = np.sin(2 * np.pi * (650 if kind == "tek" else 480) * t)
    return (x * 0.6 + ring) * np.exp(-t / (0.02 if kind == "tek" else 0.03)) * vel * (0.3 if kind == "tek" else 0.18)


# --------------------------------------------------------- Dappled forest ---

def dappled_forest():
    """'Podzimní listí': A major / F# minor, 3/4 at 84 BPM, guitar, flute, falling leaves."""
    CH = {"A": (45, (57, 61, 64, 69)), "E/G#": (44, (56, 59, 64, 68)), "F#m7": (42, (57, 61, 64, 66)),
          "Dmaj7": (38, (57, 61, 62, 66)), "Bm7": (35, (57, 62, 64, 66)), "Esus": (40, (57, 59, 64, 69)),
          "C#m7": (37, (56, 59, 64, 68))}
    A = ["A", "E/G#", "F#m7", "Dmaj7", "A", "C#m7", "Bm7", "Esus"]
    B = ["F#m7", "C#m7", "Dmaj7", "A", "Bm7", "C#m7", "Dmaj7", "Esus"]
    form = [("intro", ["A", "Dmaj7", "A", "Esus"]), ("A", A), ("B", B), ("A2", A), ("break", ["F#m7", "Dmaj7", "Bm7", "Esus"]),
            ("B", B), ("A2", A), ("outro", ["Dmaj7", "Esus", "A", "A"])]
    melA = notes("E5:1 A5:1 B5:1 | C#6:2 B5:1 | A5:1 F#5:1 E5:1 | F#5:3 | E5:1 A5:1 C#6:1 | E6:2 D6:1 | C#6:1 B5:1 A5:1 | B5:3")
    melB = notes("A5:2 C#6:1 | B5:2 G#5:1 | F#5:1 A5:1 D6:1 | C#6:3 | D6:1.5 C#6:.5 B5:1 | G#5:1 A5:1 B5:1 | A5:1 F#5:1 D5:1 | E5:3")
    s = Song(84, 3, sum(len(c) for _, c in form))
    s.add(noise_wind(s.seconds - 8, 0.8, 700), 0, pan=0.3)  # wind in the leaves
    bar = 0
    for sec, chords in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            t0 = s.t(bar)
            last = sec == "outro" and i == len(chords) - 1
            hold = s.bar * (3 if last else 1)
            fade = 1 - 0.15 * i if sec == "outro" else 1
            for k, m in enumerate(v[:3]):
                s.add(pad(m - 12, hold, 0.4 * fade), t0, pan=-0.5 + 0.5 * k)
            if not last:  # fingerpicked guitar: bass, then the chord tones up and down
                pick = [b, v[0], v[1], v[2], v[3], v[2]]
                for st in range(6):
                    s.add(guitar(pick[st] + (12 if st else 0), s.beat * 0.9, h(0.75 if st == 0 else 0.5, 0.06) * fade, 0.45),
                          h(t0 + st * s.beat / 2, 0.008), pan=-0.35 + 0.12 * st)
                if sec in ("A", "B", "A2"):
                    s.add(bass(b, s.bar * 0.9, 0.6 * fade), t0)
            else:
                for k, m in enumerate([b] + list(v)):
                    s.add(guitar(m + 12, s.bar * 2, 0.6, 0.45), t0 + k * 0.06, pan=-0.4 + 0.2 * k)
            for _ in range(int(rng.integers(0, 3))):  # a leaf falls: a tiny high sparkle
                s.add(shimmer(int(rng.choice(v)) + 24, 0.3, 0.35), t0 + rng.uniform(0, s.bar), pan=rng.uniform(-0.9, 0.9))
            bar += 1
    s.melody(4, melA, flute, 1.0, pan=0.15)
    s.melody(12, melB, flute, 1.0, pan=0.15)
    s.melody(12, melB, guitar, 0.5, shift=-12, pan=-0.3)
    s.melody(20, melA, flute, 1.0, pan=0.15)
    s.melody(20, melA, bell, 0.35, shift=12, pan=-0.3)
    s.melody(32, melB, flute, 1.0, pan=0.15)
    s.melody(40, melA, flute, 0.9, pan=0.15)
    s.melody(40, melA, guitar, 0.5, pan=-0.3)
    return s, "Podzimní listí", 2.8, 0.38


# ------------------------------------------------------------------ Desert ---

def desert():
    """'Písečné duny': D Phrygian dominant, 92 BPM, hand drums, oud, reed, drone."""
    CH = {"D": (38, (54, 57, 62)), "Eb": (39, (55, 58, 63)), "Cm": (36, (55, 60, 63)), "Gm": (43, (55, 58, 62)),
          "Bb": (34, (53, 58, 62))}
    A = ["D", "D", "Eb", "D", "Cm", "Bb", "Eb", "D"]
    B = ["Gm", "Gm", "Cm", "D", "Gm", "Bb", "Eb", "D"]
    form = [("intro", ["D", "D", "Eb", "D"]), ("A", A), ("B", B), ("A2", A), ("break", ["D", "Eb", "D", "D"]),
            ("B", B), ("A2", A), ("outro", ["D", "Eb", "D", "D"])]
    melA = notes("D5:1 Eb5:1 F#5:1 G5:1 | A5:3 G5:1 | F#5:1 G5:.5 F#5:.5 Eb5:2 | D5:4 | "
                 "G5:1 F#5:1 Eb5:1 D5:1 | C5:1 D5:1 Eb5:2 | F#5:1 G5:1 F#5:1 Eb5:1 | D5:4")
    melB = notes("Bb5:2 A5:1 G5:1 | A5:2 Bb5:1 A5:1 | G5:1 F#5:1 Eb5:1 D5:1 | F#5:4 | "
                 "Bb5:1 C6:1 D6:2 | C6:1 Bb5:1 A5:2 | G5:1 F#5:1 Eb5:1 F#5:1 | D5:4")
    groove = [(0, "doum"), (1, "tek"), (1.5, "ka"), (2, "doum"), (2.5, "doum"), (3, "tek"), (3.5, "ka")]
    s = Song(92, 4, sum(len(c) for _, c in form))
    s.add(drone(26, s.seconds - 8, 0.8), 0)        # low D
    s.add(noise_wind(s.seconds - 8, 1.0, 1500), 0, pan=-0.2)  # sand in the wind
    bar = 0
    for sec, chords in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            t0 = s.t(bar)
            last = sec == "outro" and i == len(chords) - 1
            fade = 1 - 0.18 * i if sec == "outro" else 1
            hold = s.bar * (2 if last else 1)
            for k, m in enumerate(v):
                s.add(pad(m - 12, hold, 0.35 * fade), t0, pan=-0.5 + 0.5 * k)
            if sec in ("A", "B", "A2") or (sec == "intro" and i >= 2):
                for bt, kind in groove:
                    s.add(hand_drum(kind, h(1.0 if kind == "doum" else 0.8, 0.08) * fade), h(t0 + bt * s.beat, 0.006),
                          pan={"doum": 0.0, "tek": 0.3, "ka": -0.3}[kind])
            if sec == "break" or sec == "outro":
                s.add(hand_drum("doum", 0.7 * fade), t0)
            if sec in ("A", "B", "A2") and not last:  # oud ostinato
                riff = [b + 12, b + 13, b + 16, b + 12, b + 19, b + 16, b + 13, b + 12]
                for st in range(8):
                    if st in (3, 6):
                        continue
                    s.add(guitar(riff[st], s.beat / 2, h(0.55, 0.06), 0.9), h(t0 + st * s.beat / 2, 0.006), pan=-0.35)
            if last:
                s.add(guitar(50, s.bar * 2, 0.7, 0.9), t0 + s.beat)
                s.add(reed(62, s.bar * 1.5, 0.7), t0 + s.beat)
            bar += 1
    s.melody(4, melA, reed, 1.0, pan=0.2)
    s.melody(12, melB, reed, 1.0, pan=0.2)
    s.melody(12, melB, guitar, 0.5, shift=-12, pan=-0.4)
    s.melody(20, melA, reed, 1.0, pan=0.2)
    s.melody(20, melA, flute, 0.5, shift=12, pan=-0.3)
    s.melody(32, melB, flute, 0.9, pan=0.2)
    s.melody(32, melB, reed, 0.6, shift=-12, pan=-0.2)
    s.melody(40, melA, reed, 1.0, pan=0.2)
    return s, "Písečné duny", 2.4, 0.35


# ------------------------------------------------ Taiga, mountains, ice, ocean ---

def waves(seconds, period=7.0, vel=1.0):
    """Surf: noise that swells and breaks every few seconds."""
    n = int(seconds * SR)
    t = np.arange(n) / SR
    spec = np.fft.rfft(rng.standard_normal(n))
    f = np.fft.rfftfreq(n, 1 / SR)
    spec *= 1 / (1 + (f / 1200) ** 2)
    x = np.fft.irfft(spec, n)
    ph = (t / period + 0.15 * np.sin(2 * np.pi * t / (period * 3.3))) % 1.0
    swell = np.where(ph < 0.7, (ph / 0.7) ** 2, np.exp(-(ph - 0.7) / 0.08))
    return x / (np.abs(x).max() + 1e-9) * (0.15 + swell) * env(n, 3.0, 3.0) * vel * 0.07


def layered(s, form, CH, chord_fn, mels):
    """Walks the form, calls chord_fn(s, t0, bar, sec, i, b, v, last, fade) per bar, then lays the melodies."""
    bar = 0
    for sec, chords in form:
        for i, c in enumerate(chords):
            b, v = CH[c]
            last = sec == "outro" and i == len(chords) - 1
            fade = 1 - 0.16 * i if sec == "outro" else 1
            chord_fn(s, s.t(bar), bar, sec, i, b, v, last, fade)
            bar += 1
    for args in mels:
        s.melody(*args[:3], **args[3]) if len(args) > 3 else s.melody(*args)


def taiga():
    """'Jehličí': E minor, 72 BPM, cold pine forest: guitar, low flute, snow."""
    CH = {"Em": (40, (55, 59, 62, 64)), "Cmaj7": (36, (55, 59, 60, 64)), "G": (43, (55, 59, 62, 67)),
          "D": (38, (54, 57, 62, 66)), "Am7": (45, (55, 60, 64, 67)), "Bsus": (47, (54, 59, 64, 66))}
    A = ["Em", "Cmaj7", "G", "D", "Em", "Cmaj7", "Am7", "Bsus"]
    B = ["Am7", "Em", "Cmaj7", "G", "Am7", "Em", "Cmaj7", "Bsus"]
    form = [("intro", ["Em", "Cmaj7", "Em", "Bsus"]), ("A", A), ("B", B), ("A", A), ("break", ["Em", "Cmaj7", "Am7", "Bsus"]),
            ("B", B), ("A", A), ("outro", ["Em", "Cmaj7", "Em", "Em"])]
    melA = notes("B4:2 E5:1 F#5:1 | G5:3 E5:1 | D5:2 B4:1 A4:1 | B4:4 | B4:1 E5:1 G5:1 B5:1 | A5:2 G5:1 E5:1 | C5:1 D5:1 E5:1 G5:1 | F#5:4")
    melB = notes("E5:2 A5:2 | G5:3 E5:1 | G5:1 F#5:1 E5:1 C5:1 | D5:4 | E5:1 G5:1 A5:2 | B5:3 G5:1 | E5:1 D5:1 C5:1 E5:1 | D#5:4")
    s = Song(72, 4, sum(len(c) for _, c in form))
    s.add(noise_wind(s.seconds - 8, 1.0, 400), 0)

    def bar_fn(s, t0, bar, sec, i, b, v, last, fade):
        hold = s.bar * (2 if last else 1)
        for k, m in enumerate(v[:3]):
            s.add(pad(m - 12, hold, 0.55 * fade), t0, pan=-0.5 + 0.5 * k)
        if last:
            for k, m in enumerate([b] + list(v)):
                s.add(guitar(m + 12, s.bar * 2, 0.6, 0.35), t0 + k * 0.08, pan=-0.4 + 0.2 * k)
            return
        for st, idx in enumerate((0, 2, 3, 1, 2, 3, 1, 2)):
            m = b + 12 if st == 0 else v[idx] + 12
            s.add(guitar(m, s.beat * 0.9, h(0.7 if st % 4 == 0 else 0.45, 0.06) * fade, 0.35), h(t0 + st * s.beat / 2, 0.008),
                  pan=-0.3 + 0.08 * st)
        if sec in ("A", "B"):
            s.add(bass(b, s.bar * 0.9, 0.7 * fade), t0)
        for _ in range(int(rng.integers(1, 4))):  # snowflakes
            s.add(shimmer(int(rng.choice(v)) + 24, 0.25, 0.25), t0 + rng.uniform(0, s.bar), pan=rng.uniform(-0.9, 0.9))

    layered(s, form, CH, bar_fn, [(4, melA, flute, {"vel": 1.0, "shift": -12, "pan": 0.15}),
                                  (12, melB, flute, {"vel": 1.0, "shift": -12, "pan": 0.15}),
                                  (12, melB, choir, {"vel": 0.5, "shift": -12}),
                                  (20, melA, flute, {"vel": 1.0, "pan": 0.15}),
                                  (32, melB, guitar, {"vel": 0.8, "pan": 0.2}),
                                  (40, melA, flute, {"vel": 1.0, "shift": -12, "pan": 0.15}),
                                  (40, melA, choir, {"vel": 0.5, "shift": -12})])
    return s, "Jehličí", 3.2, 0.42


def mountains():
    """'Nad údolím': D Mixolydian, 74 BPM, wide and noble: horn, choir, timpani."""
    CH = {"D": (38, (54, 57, 62, 66)), "C/D": (38, (55, 60, 64, 67)), "G": (43, (55, 59, 62, 67)),
          "Bm7": (47, (54, 57, 62, 64)), "Em7": (40, (55, 59, 62, 64)), "A": (45, (57, 61, 64, 69))}
    A = ["D", "C/D", "G", "D", "Bm7", "Em7", "C/D", "A"]
    B = ["G", "D", "Em7", "Bm7", "G", "D", "C/D", "A"]
    form = [("intro", ["D", "C/D", "D", "C/D"]), ("A", A), ("B", B), ("A", A), ("break", ["G", "D", "C/D", "A"]),
            ("B", B), ("A", A), ("outro", ["G", "C/D", "D", "D"])]
    melA = notes("A4:2 D5:1 E5:1 | F#5:3 D5:1 | G5:2 B5:2 | A5:4 | F#5:1 E5:1 D5:1 F#5:1 | E5:2 B4:2 | C5:1 E5:1 G5:1 C6:1 | A5:4")
    melB = notes("B5:2 D6:2 | A5:3 F#5:1 | G5:2 E5:1 G5:1 | F#5:4 | B5:1 A5:1 G5:1 B5:1 | A5:2 F#5:2 | G5:1 E5:1 C5:1 E5:1 | E5:4")
    s = Song(74, 4, sum(len(c) for _, c in form))
    s.add(noise_wind(s.seconds - 8, 1.2, 600), 0, pan=-0.3)

    def bar_fn(s, t0, bar, sec, i, b, v, last, fade):
        hold = s.bar * (2.5 if last else 1)
        for k, m in enumerate(v):
            s.add(choir(m - 12, hold, 0.55 * fade), t0, pan=-0.6 + 0.4 * k)
        s.add(bass(b, s.bar * 0.95 if not last else hold, 0.8 * fade), t0)
        if sec in ("A", "B") or last:
            s.add(thud(0.8 * fade), t0)
            if sec == "B":
                s.add(thud(0.45), t0 + 2 * s.beat)
        if not last:
            for st in range(4):  # broad piano quarter notes
                s.add(piano(v[st] + 12 * (st == 3), s.beat, h(0.35, 0.05) * fade), h(t0 + st * s.beat), pan=-0.3 + 0.2 * st)

    layered(s, form, CH, bar_fn, [(4, melA, horn, {"vel": 1.0, "pan": 0.1}),
                                  (12, melB, horn, {"vel": 0.9, "pan": 0.1}),
                                  (12, melB, choir, {"vel": 0.7}),
                                  (20, melA, flute, {"vel": 0.9, "shift": 12, "pan": 0.2}),
                                  (20, melA, horn, {"vel": 0.6, "pan": -0.1}),
                                  (32, melB, horn, {"vel": 1.0, "pan": 0.1}),
                                  (40, melA, horn, {"vel": 1.0, "pan": 0.1}),
                                  (40, melA, choir, {"vel": 0.7})])
    return s, "Nad údolím", 4.5, 0.5


def ice():
    """'Ledová tišina': E major with Lydian A#, 58 BPM, fragile: music box, glass, choir, no bass."""
    CH = {"Emaj9": (40, (56, 59, 63, 66)), "C#m9": (37, (56, 59, 63, 64)), "Amaj7#11": (45, (56, 61, 63, 64)),
          "B6": (47, (54, 59, 63, 68)), "G#m7": (44, (54, 59, 63, 66))}
    A = ["Emaj9", "Amaj7#11", "C#m9", "B6", "Emaj9", "G#m7", "Amaj7#11", "B6"]
    form = [("intro", ["Emaj9", "Amaj7#11", "Emaj9", "B6"]), ("A", A), ("B", ["C#m9", "G#m7", "Amaj7#11", "Emaj9", "C#m9", "G#m7", "Amaj7#11", "B6"]),
            ("A", A), ("outro", ["Amaj7#11", "Emaj9", "Emaj9", "Emaj9"])]
    melA = notes("B5:1 E6:1 D#6:2 | C#6:3 A#5:1 | B5:2 G#5:2 | F#5:4 | G#5:1 B5:1 E6:2 | D#6:2 B5:2 | C#6:1 B5:1 A#5:2 | B5:4")
    melB = notes("E6:3 D#6:1 | B5:4 | C#6:2 A#5:2 | G#5:4 | E6:2 F#6:2 | D#6:4 | C#6:2 A#5:1 C#6:1 | B5:4")
    s = Song(58, 4, sum(len(c) for _, c in form))
    s.add(noise_wind(s.seconds - 8, 1.1, 2500), 0, pan=0.2)

    def bar_fn(s, t0, bar, sec, i, b, v, last, fade):
        hold = s.bar * (2.5 if last else 1)
        for k, m in enumerate(v):
            s.add(choir(m, hold, 0.4 * fade), t0, pan=-0.6 + 0.4 * k)
        if not last:
            for st in range(8):
                if rng.random() < 0.6:
                    s.add(glass(v[st % 4] + 24, s.beat / 2, h(0.3, 0.08) * fade), h(t0 + st * s.beat / 2, 0.03),
                          pan=rng.uniform(-0.8, 0.8))
        for _ in range(int(rng.integers(2, 5))):
            s.add(shimmer(int(rng.choice(v)) + 36, 0.2, 0.25), t0 + rng.uniform(0, s.bar), pan=rng.uniform(-0.9, 0.9))
        if last:
            s.add(bell(76, s.bar * 2, 0.5), t0 + s.beat, pan=0.3)

    layered(s, form, CH, bar_fn, [(4, melA, music_box, {"vel": 1.0, "pan": 0.2}),
                                  (4, melA, piano, {"vel": 0.35, "shift": -12, "pan": -0.2}),
                                  (12, melB, glass, {"vel": 1.0, "pan": 0.1}),
                                  (12, melB, choir, {"vel": 0.6, "shift": -12}),
                                  (20, melA, music_box, {"vel": 1.0, "pan": 0.2}),
                                  (20, melA, bell, {"vel": 0.35, "shift": -12, "pan": -0.3})])
    return s, "Ledová tišina", 5.0, 0.55


def ocean():
    """'Vlny': G major, rocking 6/8 (3/4 at 108), harp, flute, surf."""
    CH = {"G": (43, (55, 59, 62, 67)), "Em7": (40, (55, 59, 62, 64)), "Cmaj7": (36, (55, 59, 64, 67)),
          "D": (38, (54, 57, 62, 66)), "Am7": (45, (55, 60, 64, 67)), "Bm7": (47, (54, 57, 62, 66))}
    A = ["G", "Em7", "Cmaj7", "D", "G", "Bm7", "Am7", "D"]
    B = ["Cmaj7", "G", "Am7", "Em7", "Cmaj7", "G", "Am7", "D"]
    form = [("intro", ["G", "Cmaj7", "G", "D"]), ("A", A), ("B", B), ("A", A), ("break", ["Em7", "Cmaj7", "Em7", "D"]),
            ("B", B), ("A", A), ("B", B), ("A", A), ("outro", ["Cmaj7", "D", "G", "G"])]
    melA = notes("D5:1 G5:1 A5:1 | B5:2 A5:1 | G5:1 E5:1 G5:1 | A5:3 | B5:1 D6:1 B5:1 | A5:2 F#5:1 | E5:1 G5:1 E5:1 | D5:3")
    melB = notes("E5:2 G5:1 | B5:2 D6:1 | C6:1 B5:1 A5:1 | B5:3 | E6:2 D6:1 | B5:2 G5:1 | A5:1 G5:1 E5:1 | F#5:3")
    s = Song(108, 3, sum(len(c) for _, c in form))
    s.add(waves(s.seconds - 8, 7.0, 1.0), 0, pan=-0.2)
    s.add(waves(s.seconds - 8, 9.3, 0.8), 0, pan=0.4)

    def bar_fn(s, t0, bar, sec, i, b, v, last, fade):
        hold = s.bar * (4 if last else 1)
        for k, m in enumerate(v[:3]):
            s.add(pad(m - 12, hold, 0.45 * fade), t0, pan=-0.5 + 0.5 * k)
        if sec != "intro":
            s.add(bass(b, s.bar * 0.95 if not last else hold, 0.55 * fade), t0)
        if not last:  # harp: rising arpeggio, two octaves
            arp = [b + 12, v[0], v[1], v[2], v[3], v[1] + 12]
            for st in range(6):
                s.add(guitar(arp[st] + 12, s.beat, h(0.55, 0.05) * fade, 0.15), t0 + st * s.beat / 2, pan=-0.5 + 0.2 * st)
        else:
            for k, m in enumerate([b] + list(v) + [v[0] + 12]):
                s.add(guitar(m + 12, s.bar * 2, 0.5, 0.15), t0 + k * 0.1, pan=-0.5 + 0.2 * k)

    layered(s, form, CH, bar_fn, [(4, melA, flute, {"vel": 1.0, "pan": 0.15}),
                                  (12, melB, flute, {"vel": 1.0, "pan": 0.15}),
                                  (12, melB, choir, {"vel": 0.45, "shift": -12}),
                                  (20, melA, bell, {"vel": 0.6, "pan": 0.25}),
                                  (20, melA, flute, {"vel": 0.8, "shift": -12, "pan": -0.1}),
                                  (32, melB, flute, {"vel": 1.0, "pan": 0.15}),
                                  (40, melA, flute, {"vel": 1.0, "pan": 0.15}),
                                  (40, melA, guitar, {"vel": 0.5, "shift": -12, "pan": -0.3}),
                                  (48, melB, bell, {"vel": 0.7, "pan": 0.25}),
                                  (48, melB, choir, {"vel": 0.5, "shift": -12}),
                                  (56, melA, flute, {"vel": 1.0, "pan": 0.15})])
    return s, "Vlny", 3.0, 0.42


SONGS = {"cornerstone": cornerstone, "crimson_void": crimson_void,
         "celestial_reach": celestial_reach, "caves": caves,
         "stone": stone, "deepstone": deepstone,
         "dappled_forest": dappled_forest, "desert": desert,
         "taiga": taiga, "mountains": mountains, "ice": ice, "ocean": ocean}


def render(name):
    s, title, rev, wet = SONGS[name]()
    L, R = s.mix.L.copy(), s.mix.R.copy()
    if name == "caves":
        d = int(s.beat * 0.75 * SR)  # echo across the cave
        for k, g in ((1, 0.35), (2, 0.18), (3, 0.09)):
            src_l, src_r = (s.mix.R, s.mix.L) if k % 2 else (s.mix.L, s.mix.R)
            L[d * k:] += g * src_l[: -d * k]
            R[d * k:] += g * src_r[: -d * k]
    dry = 1 - wet * 0.6
    L2 = L * dry + reverb(L, rev, seed=11) * wet
    R2 = R * dry + reverb(R, rev, seed=12) * wet
    end = len(L2)
    lvl = np.abs(L2) + np.abs(R2)
    while end > SR and lvl[end - SR:end].max() < 1e-4 * lvl.max():
        end -= SR // 10
    L2, R2 = L2[:end], R2[:end]
    peak = max(np.abs(L2).max(), np.abs(R2).max())
    L2, R2 = L2 / peak * 0.89, R2 / peak * 0.89
    f = int(4 * SR)
    L2[-f:] *= np.linspace(1, 0, f)
    R2[-f:] *= np.linspace(1, 0, f)
    wav = os.path.join(OUT, name + ".wav")
    with wave.open(wav, "wb") as w:
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes((np.stack([L2, R2], axis=1) * 32767).astype("<i2").tobytes())
    mp3 = os.path.join(OUT, name + ".mp3")
    subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", wav, "-af", "highpass=f=30", "-b:a", "192k",
                    "-metadata", "title=" + title, "-metadata", "album=VoxelCraft", mp3], check=True)
    os.remove(wav)
    print(mp3, title, f"{len(L2) / SR:.1f} s")


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    for n in sys.argv[1:] or list(SONGS):
        render(n)
