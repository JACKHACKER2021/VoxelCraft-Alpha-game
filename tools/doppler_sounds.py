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


SOUNDS = {
    "doppler_dig_stone_1": lambda: dig_stone(0),
    "doppler_dig_stone_2": lambda: dig_stone(1),
    "doppler_dig_stone_3": lambda: dig_stone(2),
    "doppler_place_1": lambda: place_block(0),
    "doppler_place_2": lambda: place_block(1),
    "doppler_vanish": vanish,
    "doppler_speak_1": lambda: speak(0),
    "doppler_speak_2": lambda: speak(1),
    "doppler_speak_3": lambda: speak(2),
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
