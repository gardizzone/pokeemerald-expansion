#!/usr/bin/env python3
"""Makes cries and sampled sound effects twice as long without changing their pitch.

`make HALF_SPEED_AUDIO=1` halves the tempo of every song, but a sample that does
not loop lasts as long as the recording does. This script stretches those
recordings, so that a player who keeps the emulator at 2x speed hears them at
their usual length.

It rewrites .wav files in place, so run it once, in a clone or worktree that is
only used for that build:

    git worktree add ../half-speed HEAD
    cd ../half-speed
    python3 dev_scripts/half_speed_audio.py
    make HALF_SPEED_AUDIO=1

Samples that a song uses too, such as drums, are left alone. Needs numpy.
"""
import glob
import os
import struct
import sys

import numpy as np

FACTOR = 2
SAMPLE_DIR = "sound/direct_sound_samples/"
# Sounds that no music uses. Looping ones are skipped when they are read.
EFFECTS = ["bicycle_bell", "register_noise", "unknown_synth_snare"] + [f"unknown_{i:02d}" for i in range(1, 18)]


def stretch(x, rate):
    """Waveform-similarity overlap-add (WSOLA)."""
    size = int(rate * 0.036) // 2 * 2  # window
    hop = size // 2
    search = int(rate * 0.009)
    total = len(x) * FACTOR
    if len(x) < size + search:
        size = max(len(x) // 3 // 2 * 2, 8)
        hop = size // 2
        search = hop // 2
    window = 0.5 - 0.5 * np.cos(2 * np.pi * (np.arange(size) + 0.5) / size)
    padded = np.concatenate([x, np.zeros(size * 2 + search * 2)])
    out = np.zeros(total + size * 2)
    # The first half window is copied as it is, to keep the attack.
    out[:hop] = padded[:hop]
    out[:size] += padded[:size] * np.where(np.arange(size) < hop, 0, window)
    position = 0
    for start in range(hop, total, hop):
        wanted = padded[position + hop:position + hop + size]
        centre = start // FACTOR
        low = max(centre - search, 0)
        area = padded[low:centre + search + size]
        score = np.correlate(area, wanted, "valid")
        energy = np.convolve(area * area, np.ones(size), "valid")
        position = low + int(np.argmax(score / np.sqrt(energy + 1e-3)))
        out[start:start + size] += padded[position:position + size] * window
    return out[:total]


def convert(path):
    data = open(path, "rb").read()
    if data[:4] != b"RIFF" or data[8:12] != b"WAVE":
        sys.exit(f"{path}: not a .wav file")
    chunks = []
    offset = 12
    while offset + 8 <= len(data):
        name, length = data[offset:offset + 4], struct.unpack_from("<I", data, offset + 4)[0]
        chunks.append([name, data[offset + 8:offset + 8 + length]])
        offset += 8 + length + (length & 1)
    fields = dict(chunks)
    form, channels, rate, _, _, bits = struct.unpack_from("<HHIIHH", fields[b"fmt "])
    if form != 1 or channels != 1 or bits not in (8, 16):
        sys.exit(f"{path}: only mono 8-bit and 16-bit PCM is supported")
    if b"smpl" in fields and struct.unpack_from("<I", fields[b"smpl"], 28)[0]:
        return False
    if bits == 8:
        samples = np.frombuffer(fields[b"data"], np.uint8).astype(float) - 128
    else:
        samples = np.frombuffer(fields[b"data"][:len(fields[b"data"]) & ~1], "<i2").astype(float)
    if b"agbl" in fields:  # the sample ends early
        samples = samples[:struct.unpack("<I", fields[b"agbl"][:4])[0]]
    samples = np.round(stretch(samples, rate))
    if bits == 8:
        pcm = (np.clip(samples, -128, 127) + 128).astype(np.uint8).tobytes()
    else:
        pcm = np.clip(samples, -32768, 32767).astype("<i2").tobytes()
    body = b"WAVE"
    for name, content in chunks:
        if name == b"agbl":
            continue
        if name == b"data":
            content = pcm
        body += name + struct.pack("<I", len(content)) + content + b"\0" * (len(content) & 1)
    with open(path, "wb") as file:
        file.write(b"RIFF" + struct.pack("<I", len(body)) + body)
    return True


def main():
    cries = sorted(glob.glob(SAMPLE_DIR + "cries/*.wav"))
    effects = [f"{SAMPLE_DIR}{name}.wav" for name in EFFECTS]
    missing = [path for path in effects if not os.path.exists(path)]
    if missing or not cries:
        sys.exit("Run this from the top of the repository. Missing: " + ", ".join(missing or ["cries"]))
    marker = SAMPLE_DIR + ".half_speed_audio"
    try:
        open(marker, "x").close()
    except FileExistsError:
        sys.exit("The samples in this folder have already been stretched.")
    done = sum(convert(path) for path in cries + effects)
    print(f"Stretched {done} of {len(cries) + len(effects)} samples.")


if __name__ == "__main__":
    main()
