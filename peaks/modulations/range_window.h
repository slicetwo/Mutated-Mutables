// Copyright 2026. MIT License, as the rest of Peaks / Dead Man's Catch.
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
