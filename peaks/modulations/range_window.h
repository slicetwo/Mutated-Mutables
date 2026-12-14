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
// Shared "Range" knob mapping for the Pique modes. Output units: 32767 = +8 V,
// so 1 V = 4096. The window moves smoothly through three anchor points:
//   fully CCW : -8 V .. 0 V
//   noon      : -5 V .. +5 V
//   fully CW  :  0 V .. +8 V

#ifndef PEAKS_MODULATIONS_RANGE_WINDOW_H_
#define PEAKS_MODULATIONS_RANGE_WINDOW_H_

#include "stmlib/stmlib.h"

namespace peaks {

const int32_t kOneVolt = 4096;

inline void ComputeRangeWindow(uint16_t range, int32_t* lo, int32_t* hi) {
  int32_t l, h;
  if (range < 32768) {
    int32_t t = range;  // 0 .. 32767
    l = -8 * kOneVolt + (3 * kOneVolt * t >> 15);
    h = (5 * kOneVolt * t >> 15);
  } else {
    int32_t t = range - 32768;  // 0 .. 32767
    l = -5 * kOneVolt + (5 * kOneVolt * t >> 15);
    h = 5 * kOneVolt + (3 * kOneVolt * t >> 15);
  }
  if (l < -32768) l = -32768;
  if (h > 32767) h = 32767;
  *lo = l;
  *hi = h;
}

inline int16_t ClipToOutput(int32_t value) {
  if (value < -32768) return -32768;
  if (value > 32767) return 32767;
  return static_cast<int16_t>(value);
}

}  // namespace peaks

#endif  // PEAKS_MODULATIONS_RANGE_WINDOW_H_
