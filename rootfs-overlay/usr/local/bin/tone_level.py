#!/usr/bin/env python3
"""Goertzel level of one frequency in a 16-bit WAV (first channel), against nearby bins.
usage: tone_level.py file.wav freq"""
import math, struct, sys, wave
w = wave.open(sys.argv[1]); f0 = float(sys.argv[2])
rate, ch = w.getframerate(), w.getnchannels()
raw = w.readframes(w.getnframes())
x = struct.unpack("<%dh" % (len(raw) // 2), raw)[::ch]
x = x[rate // 2:]                       # skip the first half second
def level(f):
    k = 2 * math.cos(2 * math.pi * f / rate); s1 = s2 = 0.0
    for v in x:
        s1, s2 = v + k * s1 - s2, s1
    return math.sqrt(max(s1 * s1 + s2 * s2 - k * s1 * s2, 0)) / len(x)
rms = math.sqrt(sum(v * v for v in x) / len(x))
tone = level(f0); ref = sum(level(f0 * r) for r in (0.71, 0.83, 1.19, 1.37)) / 4
print("rms %.0f  tone %.2f  nearby %.2f  ratio %.1f dB" % (rms, tone, ref, 20 * math.log10(tone / max(ref, 1e-9))))
