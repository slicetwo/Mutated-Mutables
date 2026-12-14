#!/usr/bin/env python3
# Decodes an update .wav and checks it against the firmware .bin.
#
# Copyright 2026 Zelikovich. MIT license (same terms as the rest of Peaks /
# Dead Man's Catch; see the copyright notice in any peaks/*.cc file).
"""Decode an FSK update .wav and check it matches the firmware .bin."""
import sys
import wave
import zlib

import numpy as np

wav_path, bin_path = sys.argv[1], sys.argv[2]
with wave.open(wav_path) as w:
    x = np.frombuffer(w.readframes(w.getnframes()), '<i2')
x = x[np.nonzero(x)[0][0]:]  # skip leading silence
edges = np.nonzero(np.diff(np.sign(x)))[0]
runs = np.diff(np.concatenate([[-1], edges, [len(x) - 1]]))
sym = np.where(runs <= 6, 0, np.where(runs <= 12, 1, 2))

out, bits, ok = bytearray(), [], 0
def flush(bits):
    global ok
    if len(bits) < 8 * (4 + 256 + 4):
        return
    b = bytes(int(''.join(map(str, bits[i:i + 8])), 2) for i in range(0, len(bits), 8))
    assert b[:4] == b'\x55' * 4, 'bad sync'
    data, crc = b[4:260], int.from_bytes(b[260:264], 'big')
    assert zlib.crc32(data) & 0xffffffff == crc, 'bad crc'
    out.extend(data)
    ok += 1
    bits.clear()
for s in sym:
    if s == 2:
        flush(bits); bits = []
    else:
        bits.append(int(s))
        if len(bits) == 8 * 264:
            flush(bits); bits = []

ref = open(bin_path, 'rb').read()
assert out[:len(ref)] == ref and not any(out[len(ref):]), 'MISMATCH'
print(f'OK: {ok} packets, CRCs valid, {len(ref)} bytes match, '
      f'{len(x) / 48000:.1f}s of audio')
