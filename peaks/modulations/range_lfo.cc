// Copyright 2026 Zelikovich.
//
// Part of Dead Man's Catch (expanded), an unofficial expansion of Tim Churches'
// Dead Man's Catch firmware, itself based on Emilie Gillet's Peaks firmware.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//
// See http://creativecommons.org/licenses/MIT/ for more information.
//
// -----------------------------------------------------------------------------
//
// Range LFO.

#include "peaks/modulations/range_lfo.h"

namespace peaks {

// Knob 1 in clocked mode, split into 7 equal zones.
static const uint8_t kRatioDivider[7]    = { 4, 3, 2, 1, 1, 1, 1 };
static const uint8_t kRatioMultiplier[7] = { 1, 1, 1, 1, 2, 3, 4 };

void RangeLfo::Init() {
  lfo_.Init();             // Also clears the LFO's sync flag...
  lfo_.set_sync(clocked_); // ...so put back the one this mode needs.
  lfo_.set_level(65535);   // Full-scale core; range/attenuation applied below.
  lfo_.set_reset_phase(0);
  lfo_.set_multiplier(1);
  divider_ = 1;
  clock_count_ = 0;
  center_ = 0;
  half_span_ = 5 * kOneVolt;
}

void RangeLfo::set_ratio(uint16_t value) {
  uint8_t index = (static_cast<uint32_t>(value) * 7) >> 16;
  uint8_t divider = kRatioDivider[index];
  if (divider != divider_) {
    divider_ = divider;
    clock_count_ = 0;
  }
  lfo_.set_multiplier(kRatioMultiplier[index]);
}

void RangeLfo::Process(const GateFlags* gate_flags, int16_t* out, size_t size) {
  const size_t kChunk = 16;
  GateFlags filtered[kChunk];
  while (size) {
    size_t n = size < kChunk ? size : kChunk;
    for (size_t i = 0; i < n; ++i) {
      GateFlags flag = gate_flags[i];
      if (clocked_ && divider_ > 1 && (flag & GATE_FLAG_RISING)) {
        // When dividing, only every Nth clock reaches the LFO: it then
        // measures an N-times longer period and restarts on that beat.
        if (clock_count_ != 0) {
          flag &= ~GATE_FLAG_RISING;
        }
        if (++clock_count_ >= divider_) {
          clock_count_ = 0;
        }
      }
      filtered[i] = flag;
    }
    lfo_.Process(filtered, out, n);
    for (size_t i = 0; i < n; ++i) {
      out[i] = ClipToOutput(center_ + (out[i] * half_span_ >> 15));
    }
    gate_flags += n;
    out += n;
    size -= n;
  }
}

}  // namespace peaks
