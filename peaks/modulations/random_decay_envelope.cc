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
// Random decay envelope.

#include "peaks/modulations/random_decay_envelope.h"

#include "stmlib/utils/dsp.h"
#include "stmlib/utils/random.h"

#include "peaks/modulations/multistage_envelope.h"
#include "peaks/resources.h"

namespace peaks {

using namespace stmlib;

void RandomDecayEnvelope::Init() {
  decay_ = 32768;
  decay_randomness_ = 0;
  velocity_ = 65535;
  velocity_randomness_ = 0;
  time_ = decay_;
  level_ = 32767;
  segment_ = 2;
  start_value_ = 0;
  value_ = 0;
  phase_ = 0;
  phase_increment_ = 0;
}

void RandomDecayEnvelope::Process(
    const GateFlags* gate_flags, int16_t* out, size_t size) {
  while (size--) {
    GateFlags gate_flag = *gate_flags++;
    if (gate_flag & GATE_FLAG_RISING) {
      // Decay time: base + random amount, up to a quarter of the knob's travel,
      // limited to the room left before the longest setting.
      int32_t base_time = decay_;
      int32_t time_window = decay_randomness_ >> 2;
      if (time_window > 65535 - base_time) {
        time_window = 65535 - base_time;
      }
      time_ = base_time + ((Random::GetWord() >> 16) * time_window >> 16);

      // Peak level: base + random amount, up to 4 V (16384), limited to the
      // room left below 8 V. Every value in the window is equally likely.
      int32_t base_level = velocity_ >> 1;
      int32_t level_window = velocity_randomness_ >> 2;
      if (level_window > 32767 - base_level) {
        level_window = 32767 - base_level;
      }
      level_ = base_level + ((Random::GetWord() >> 16) * level_window >> 16);

      // Retrigger from wherever the envelope is now.
      start_value_ = value_;
      segment_ = 0;
      phase_ = 0;
    } else if (segment_ < 2 && phase_ < phase_increment_) {
      // The phase wrapped: the current segment is over.
      start_value_ = segment_ == 0 ? level_ : 0;
      ++segment_;
      phase_ = 0;
    }

    int32_t target;
    EnvelopeShape shape;
    if (segment_ == 0) {
      phase_increment_ = lut_env_increments[0];  // Shortest time: ~0.5 ms.
      target = level_;
      shape = ENV_SHAPE_LINEAR;
    } else if (segment_ == 1) {
      phase_increment_ = lut_env_increments[time_ >> 8];
      target = 0;
      shape = ENV_SHAPE_EXPONENTIAL;
    } else {
      phase_increment_ = 0;
      value_ = 0;
      *out++ = 0;
      continue;
    }

    int32_t a = start_value_;
    uint16_t t = Interpolate824(
        lookup_table_table[LUT_ENV_LINEAR + shape], phase_);
    value_ = a + ((target - a) * (t >> 1) >> 15);
    phase_ += phase_increment_;
    *out++ = value_;
  }
}

}  // namespace peaks
