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
// Random voltage in the spirit of Marbles' X section (no deja vu, no
// quantizer). A trigger draws a new value.
//   Knob 1 - Steps: smooth glides (fully CCW) to instant steps (fully CW),
//            as on Marbles; the glide follows the time between triggers.
//   Knob 2 - Spread: noon = no randomness (middle of the window).
//            Noon -> CCW: Marbles-style spread (bell at ~10:00, even at ~9:00,
//            extremes fully CCW). Noon -> CW: even spread, width growing.
//   Knob 3 - Bias: tilts the odds towards low or high values.
//   Knob 4 - Range: shared range window (-8..0 V / +-5 V / 0..+8 V).

#ifndef PEAKS_MODULATIONS_RANDOM_VOLTAGE_H_
#define PEAKS_MODULATIONS_RANDOM_VOLTAGE_H_

#include "stmlib/stmlib.h"

#include "peaks/gate_processor.h"

namespace peaks {

class RandomVoltage {
 public:
  RandomVoltage() { }
  ~RandomVoltage() { }

  void Init();
  void Process(const GateFlags* gate_flags, int16_t* out, size_t size);

  void Configure(uint16_t* parameter, ControlMode control_mode) {
    if (control_mode == CONTROL_MODE_HALF) {
      steps_ = 0;
      spread_ = parameter[0];
      bias_ = parameter[1];
      range_ = 32768;
    } else {
      // Like Marbles: fully CCW = smoothest glide, fully CW = instant steps.
      steps_ = 65535 - parameter[0];
      spread_ = parameter[1];
      bias_ = parameter[2];
      range_ = parameter[3];
    }
  }

 private:
  uint16_t Draw();  // New position in the range window, 0 .. 65535.

  uint16_t steps_;
  uint16_t spread_;
  uint16_t bias_;
  uint16_t range_;

  int32_t start_;   // Positions in the window, 0 .. 65535.
  int32_t target_;
  int32_t value_;
  uint32_t glide_phase_;
  uint32_t glide_increment_;

  uint32_t counter_;   // Samples since the last trigger.
  uint32_t interval_;  // Samples between the last two triggers.

  DISALLOW_COPY_AND_ASSIGN(RandomVoltage);
};

}  // namespace peaks

#endif  // PEAKS_MODULATIONS_RANDOM_VOLTAGE_H_
