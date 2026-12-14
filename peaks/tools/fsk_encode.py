#!/usr/bin/env python3
#
# Python 3 port of stm_audio_bootloader/fsk/encoder.py and
# audio_stream_writer.py.
#
# Original code: Copyright 2013 Emilie Gillet (Mutable Instruments), MIT license.
# Python 3 port: Copyright 2026 Zelikovich, MIT license.
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
"""Python 3 port of Mutable Instruments' stm_audio_bootloader FSK encoder.

Turns a Peaks / Dead Man's Catch firmware .bin into a .wav for the audio
bootloader. Same protocol and default Peaks settings as the original:
  -s 48000 -b 16 -n 8 -z 4 -p 256, 1024-byte pages.

Usage: python3 fsk_encode.py build/peaks/peaks.bin [-o out.wav]
"""
import argparse
import wave
import zlib

import numpy as np


class FskEncoder:
    def __init__(self, sample_rate=48000, pause_period=16, one_period=8,
                 zero_period=4, packet_size=256):
        self.sr = sample_rate
        self.durations = [zero_period, one_period, pause_period]
        self.packet_size = packet_size
        self.state = 1

    def _encode(self, symbols):
        total = sum(self.durations[s] for s in symbols)
        signal = np.zeros(total)
        state, i = self.state, 0
        for s in symbols:
            d = self.durations[s]
            signal[i:i + d] = state
            state = -state
            i += d
        self.state = state
        return signal

    def _blank(self, duration):
        n = int(duration * self.sr / self.durations[2]) + 1
        return self._encode([2] * n)

    def _packet(self, data):
        data = data.ljust(self.packet_size, b'\x00')
        crc = zlib.crc32(data) & 0xffffffff
        payload = [0x55] * 4 + list(data) + list(crc.to_bytes(4, 'big'))
        symbols = [(b >> (7 - k)) & 1 for b in payload for k in range(8)]
        return self._encode(symbols)

    def code(self, data, page_size=1024, blank_duration=0.06):
        yield np.zeros(self.sr)
        yield self._blank(1.0)
        if len(data) % page_size:
            data += b'\x00' * (page_size - len(data) % page_size)
        packets_per_page = page_size // self.packet_size
        for n, off in enumerate(range(0, len(data), self.packet_size), 1):
            yield self._packet(data[off:off + self.packet_size])
            if n % packets_per_page == 0:
                yield self._blank(blank_duration)
        yield self._blank(1.0)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('bin')
    p.add_argument('-o', '--output')
    p.add_argument('-s', '--sample_rate', type=int, default=48000)
    p.add_argument('-b', '--pause_period', type=int, default=16)
    p.add_argument('-n', '--one_period', type=int, default=8)
    p.add_argument('-z', '--zero_period', type=int, default=4)
    p.add_argument('-p', '--packet_size', type=int, default=256)
    a = p.parse_args()

    out = a.output or (a.bin[:-4] if a.bin.endswith('.bin') else a.bin) + '.wav'
    with open(a.bin, 'rb') as f:
        data = f.read()
    enc = FskEncoder(a.sample_rate, a.pause_period, a.one_period,
                     a.zero_period, a.packet_size)
    with wave.open(out, 'wb') as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(a.sample_rate)
        for block in enc.code(data):
            w.writeframes((np.clip(block, -1, 1) * 32767).astype('<i2').tobytes())
    print(out)


if __name__ == '__main__':
    main()
