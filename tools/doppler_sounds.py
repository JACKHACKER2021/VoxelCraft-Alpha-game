#!/usr/bin/env python3
"""Sounds for Doppler (being built, for the Halloween event), the Halloween double that copies the player: it mines and
builds like a player, only a little wrong; it speaks in a broken echo of a voice
and vanishes as if pulled backwards. Built from tools/player_sounds.py (numpy + scipy).

    python3 tools/doppler_sounds.py  ->  assets_src/sounds/doppler/*.ogg
                                         assets_src/sounds/doppler_sounds_demo.mp3
"""
import os
import subprocess
import sys

import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import player_sounds as ps  # noqa: E402
from player_sounds import (SR, n_of, at, norm, grains, thud, blip, voice, whoosh, bandpass, lowpass,  # noqa: E402
                           highpass, env_ad, resonator, finish, write_wav)

rng = np.random.default_rng(1031)
ps.rng = rng
OUT = os.path.join(ps.ROOT, "assets_src", "sounds", "doppler")
DEMO = os.path.join(ps.ROOT, "assets_src", "sounds", "doppler_sounds_demo.mp3")


def detune(x, factor):
    idx = np.arange(0, len(x) - 1, factor)
    return np.interp(idx, np.arange(len(x)), x)


def ghost_tail(x, delay=0.11, gain=0.35, times=3, factor=0.97):
    """A slightly lower, quieter copy that comes back a moment later: the 'wrong' echo."""
    out = np.concatenate([x, np.zeros(n_of(delay * times + 0.3))])
    for k in range(1, times + 1):
        y = detune(x, factor ** k) * gain ** k
        i = n_of(delay * k)
        out[i:i + len(y)] += y[: len(out) - i]
    return out


def reverse_swell(x):
    y = x[::-1].copy()
    return y * np.linspace(0, 1, len(y)) ** 2


SFX = os.path.join(ps.ROOT, "app", "src", "main", "assets", "sounds")


def load(name):
    """Reads one of the game's own sounds (mono, 44.1 kHz)."""
    raw = subprocess.run(["ffmpeg", "-loglevel", "error", "-i", os.path.join(SFX, name), "-ac", "1", "-ar", str(SR),
                          "-f", "s16le", "-"], capture_output=True, check=True).stdout
    return np.frombuffer(raw, np.int16).astype(float) / 32768


def doppler_version(x, factor):
    """The game's sound, a little lower, with a faint tremble and the late lower echo."""
    y = detune(x, factor)
    y = y * (1 + 0.12 * np.sin(2 * np.pi * 11 * np.arange(len(y)) / SR))
    return ghost_tail(norm(y), 0.12, 0.3, 2, 0.93)


# ------------------------------------------------------------------ sounds ---

def dig_stone(k=0):
    """Mining stone: the game's stone dig sound (Minetest Game, Benboncan, CC BY 3.0), made wrong."""
    return doppler_version(load(f"dig_{k + 1}.ogg"), (0.93, 0.95, 0.91)[k])


def place_block(k=0):
    """Placing a block: the game's stone place sound (Minetest Game, Mito551, CC BY-SA 3.0), made wrong."""
    return doppler_version(load(f"place_stone_{k + 1}.ogg"), (0.92, 0.94)[k])


def vanish():
    """Doppler disappears: its own last sound sucked backwards, a breath, then nothing."""
    n = n_of(0.9)
    air = whoosh(0.9, 4000, 300, 2.0)
    sucked = reverse_swell(ghost_tail(dig_stone(), 0.07, 0.6, 4, 0.9))
    low = np.sin(2 * np.pi * np.cumsum(np.linspace(140, 40, n)) / SR) * np.linspace(0, 1, n) ** 3
    snap = at((0, blip(100, 8000, 0.003), 1.0), (0.004, blip(100, 3000, 0.01), 0.4))
    whisper = voice(0.5, [(0, 120), (1, 90)], ["a", "uh"], breath=4.0, jitter=0.03) * np.linspace(1, 0, n_of(0.5)) ** 2
    body = at((0, air, 0.5), (0.9 - len(sucked) / SR, sucked, 0.7), (0, low * 0.5, 1.0), (0.1, whisper, 0.25))
    return at((0, body, 1.0), (0.9, snap, 0.8))


def speak(k=0):
    """Doppler tries to talk like the player: short syllables, a little off-pitch,
    gliding where a person would not, each with a lower ghost copy under it."""
    plans = [
        [(0.18, (150, 170, 140), ("uh", "e")), (0.1, None, None), (0.26, (165, 150, 120), ("a", "o"))],
        [(0.14, (160, 175, 160), ("e", "i")), (0.07, None, None), (0.14, (155, 150, 140), ("a", "uh")),
         (0.08, None, None), (0.3, (150, 175, 95), ("o", "u"))],
        [(0.4, (140, 150, 70), ("uh", "a", "o", "u"))],  # a long falling 'huuh?'
    ][k]
    parts, t = [], 0.0
    for d, f, v in plans:
        if f is None:
            t += d
            continue
        f0 = [(0, f[0]), (0.5, f[1]), (1, f[2])]
        syl = voice(d, f0, list(v), breath=0.35, jitter=0.02, shimmer=0.2, h_start=0.02)
        under = voice(d, [(p, x * 0.5) for p, x in f0], list(v), breath=0.2, jitter=0.03)  # an octave below
        parts += [(t, syl, 1.0), (t + 0.012, under, 0.55)]
        t += d
    x = at(*parts)
    # a slightly wrong 'radio' colour and a tremble
    x = norm(bandpass(x, 180, 3800) + 0.25 * x)
    x *= 1 + 0.25 * np.sin(2 * np.pi * 9 * np.arange(len(x)) / SR)
    return ghost_tail(x, 0.16, 0.3, 2, 0.9)


# --------------------------------------------------------- spoken sentences ---

LINES = {  # Doppler copies the player and wants to take its place
    "doppler_line_1": "Hello... it's me.",
    "doppler_line_2": "Why are you running? I am you.",
    "doppler_line_3": "I will build it again. Better.",
    "doppler_line_4": "Don't turn around.",
    "doppler_line_5": "Your house... is mine now.",
    "doppler_line_6": "Play with me.",
}


def tts(text, pitch=35, speed=120, voice_name="en-us"):
    """English speech from espeak-ng (needs the espeak-ng program)."""
    raw = subprocess.run(["espeak-ng", "-v", voice_name, "-p", str(pitch), "-s", str(speed), "--stdout", text],
                         capture_output=True, check=True).stdout
    wav = os.path.join(OUT, "_tts.wav")
    with open(wav, "wb") as f:
        f.write(raw)
    out = subprocess.run(["ffmpeg", "-loglevel", "error", "-i", wav, "-ac", "1", "-ar", str(SR), "-f", "s16le", "-"],
                         capture_output=True, check=True).stdout
    os.remove(wav)
    return np.frombuffer(out, np.int16).astype(float) / 32768


def distorted_line(text, k):
    x = norm(tts(text, pitch=30 + 5 * (k % 3), speed=115 - 5 * (k % 2)))
    low = detune(x, 0.62)                 # a deep second voice under it (slower, lower)
    low = low[: len(x)] if len(low) >= len(x) else np.pad(low, (0, len(x) - len(low)))
    hi = detune(x, 1.03)[: len(x)]
    hi = np.pad(hi, (0, len(x) - len(hi)))
    y = norm(x) + 0.45 * norm(low) + 0.2 * norm(hi)
    y = np.tanh(norm(bandpass(y, 150, 4500) + 0.4 * y) * 1.8)    # broken radio, a little overdriven
    crush = 3                                                      # coarse, digital edges
    y = np.repeat(y[::crush], crush)[: len(y)]
    y = lowpass(y, 6000)
    y *= 1 + 0.3 * np.sin(2 * np.pi * (7 + k) * np.arange(len(y)) / SR)
    pre = reverse_swell(ghost_tail(y[: n_of(0.35)], 0.05, 0.6, 3, 0.95))  # the first word sucked in backwards
    return ghost_tail(at((0, pre, 0.5), (len(pre) / SR - 0.05, y, 1.0)), 0.2, 0.32, 2, 0.88)


# ----------------------------------------------------------------- jumpscare ---

def jumpscare(k=0):
    """A short rising build, then a loud dissonant screech, a boom and (k=1) a shout."""
    n = n_of(0.9)
    t = np.arange(n) / SR
    screech = np.zeros(n)
    for f in (880, 932, 1245, 1319, 1760, 1865):   # clashing notes, all at once
        ph = 2 * np.pi * np.cumsum(f * (1 + 0.02 * np.sin(2 * np.pi * 23 * t + f))) / SR
        screech += np.sign(np.sin(ph)) * 0.3 + np.sin(2 * ph) * 0.2
    screech = norm(bandpass(screech, 500, 9000)) * env_ad(n, 0.002, 0.35)
    burst = norm(highpass(rng.standard_normal(n), 800)) * env_ad(n, 0.001, 0.12)
    boom = np.sin(2 * np.pi * np.cumsum(45 + 120 * np.exp(-t / 0.03)) / SR) * env_ad(n, 0.001, 0.4)
    build = reverse_swell(norm(highpass(rng.standard_normal(n_of(0.45)), 2000)))
    items = [(0, build, 0.35), (0.45, screech, 0.9), (0.45, burst, 0.6), (0.45, boom, 1.0)]
    if k == 1:
        shout = distorted_line("Found you!", 3)
        items.append((0.47, np.tanh(norm(shout) * 3), 0.8))
    return at(*items)


def jumpscare_extra():
    """The big one: whisper and a speeding heart, a rising drone, sudden silence,
    then an inhuman distorted scream with a screech, a boom and glitches, and ringing ears."""
    build_len = 3.0
    nb = n_of(build_len)
    t = np.arange(nb) / SR
    # a rising, beating drone
    f = np.geomspace(55, 110, nb)
    drone = sum(np.sin(2 * np.pi * np.cumsum(f * r) / SR) for r in (1.0, 1.007, 1.5, 2.01))
    drone = norm(drone) * (t / build_len) ** 2 * 0.5
    # heartbeat speeding up
    beats, tb, gap = [], 0.0, 0.8
    while tb < build_len - 0.2:
        for off, g in ((0, 1.0), (0.22, 0.7)):
            hb = np.sin(2 * np.pi * 50 * np.arange(n_of(0.15)) / SR) * env_ad(n_of(0.15), 0.002, 0.04)
            beats.append((tb + off, hb, g * (0.4 + 0.6 * tb / build_len)))
        tb += gap
        gap = max(0.32, gap * 0.82)
    heart = at(*beats)
    whisper = norm(bandpass(tts("I see you.", pitch=20, speed=100), 1500, 7000))
    whisper = ghost_tail(whisper * 0.6, 0.18, 0.4, 3, 0.97)
    hiss = norm(highpass(rng.standard_normal(nb), 3000)) * (t / build_len) ** 3 * 0.25
    build = at((0, drone, 1.0), (0, heart, 0.9), (0.4, whisper, 0.5), (0, hiss, 1.0))
    build[-n_of(0.05):] *= np.linspace(1, 0, n_of(0.05))  # cut dead

    # the scare
    ns = n_of(1.6)
    ts = np.arange(ns) / SR
    scream = np.zeros(ns)
    for f0, v in ((620, ("a", "e")), (480, ("a", "o")), (870, ("e", "i"))):
        sc = voice(1.6, [(0, f0 * 1.15), (0.1, f0), (1, f0 * 0.7)], list(v), breath=0.8, jitter=0.08, shimmer=0.5, h_start=0.0)
        scream += norm(sc)
    scream = np.tanh(norm(scream) * 5) * env_ad(ns, 0.002, 0.7)
    cluster = np.zeros(ns)
    for fq in (1046, 1108, 1480, 1568, 2093, 2217):
        cluster += np.sign(np.sin(2 * np.pi * np.cumsum(fq * (1 + 0.03 * np.sin(2 * np.pi * 31 * ts + fq))) / SR))
    cluster = norm(bandpass(cluster, 700, 10000)) * env_ad(ns, 0.001, 0.5)
    boom = np.sin(2 * np.pi * np.cumsum(38 + 140 * np.exp(-ts / 0.025)) / SR) * env_ad(ns, 0.001, 0.6)
    crack = norm(highpass(rng.standard_normal(ns), 500)) * env_ad(ns, 0.0005, 0.06)
    hit = at((0, scream, 0.9), (0, cluster, 0.55), (0, boom, 1.0), (0, crack, 0.8))
    # glitch: stutter little slices of the hit
    sl = hit[n_of(0.25): n_of(0.31)]
    glitch = np.concatenate([sl * (0.8 ** i) for i in range(7)])
    ring = np.sin(2 * np.pi * 4200 * np.arange(n_of(2.5)) / SR) * env_ad(n_of(2.5), 0.05, 1.0) * 0.08  # ringing ears
    scare = at((0, hit, 1.0), (0.5, glitch, 0.6), (0.4, ring, 1.0))
    return at((0, build, 0.3), (build_len + 0.35, scare, 1.0))


SOUNDS = {
    "doppler_dig_stone_1": lambda: dig_stone(0),
    "doppler_dig_stone_2": lambda: dig_stone(1),
    "doppler_dig_stone_3": lambda: dig_stone(2),
    "doppler_place_1": lambda: place_block(0),
    "doppler_place_2": lambda: place_block(1),
    "doppler_vanish": vanish,
    "doppler_speak_1": lambda: distorted_line("Hello.", 0),
    "doppler_speak_2": lambda: distorted_line("Who are you?", 1),
    "doppler_speak_3": lambda: distorted_line("I am here.", 2),
    **{name: (lambda text=text, k=k: distorted_line(text, k)) for k, (name, text) in enumerate(LINES.items())},
    "doppler_jumpscare_1": lambda: jumpscare(0),
    "doppler_jumpscare_2": lambda: jumpscare(1),
    "doppler_jumpscare_extra": jumpscare_extra,
}


def main():
    os.makedirs(OUT, exist_ok=True)
    demo, t = [], 0.0
    for name, make in SOUNDS.items():
        x = finish(make())
        wav = os.path.join(OUT, name + ".wav")
        write_wav(wav, x)
        subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", wav, "-c:a", "libvorbis", "-q:a", "5",
                        wav[:-4] + ".ogg"], check=True)
        os.remove(wav)
        print(f"{int(t // 60)}:{int(t % 60):02d}  {name}  ({len(x) / SR:.2f} s)")
        demo += [x, np.zeros(n_of(0.9))]
        t += len(x) / SR + 0.9
    wav = DEMO[:-4] + ".wav"
    write_wav(wav, np.concatenate(demo))
    subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", wav, "-b:a", "160k",
                    "-metadata", "title=VoxelCraft – Doppler", DEMO], check=True)
    os.remove(wav)
    print(DEMO, f"{t:.0f} s")


if __name__ == "__main__":
    main()
