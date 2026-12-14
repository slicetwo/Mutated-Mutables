// Copyright 2026. MIT License, as the rest of Peaks / Dead Man's Catch.
//
// -----------------------------------------------------------------------------
//
// Range LFO, in two flavours:
//   free (reset)  : knob 1 = rate, a trigger restarts the cycle.
//   clocked       : knob 1 = ratio to the incoming clock (/4 /3 /2 x1 x2 x3 x4);
//                   tempo follows the triggers (and the button, as tap tempo).
// Knob 2 = shape, knob 3 = range window, knob 4 = attenuation towards the
// middle of the window.

#ifndef PEAKS_MODULATIONS_RANGE_LFO_H_
#define PEAKS_MODULATIONS_RANGE_LFO_H_

#include "stmlib/stmlib.h"

#include "peaks/gate_processor.h"
#include "peaks/modulations/lfo.h"
#include "peaks/modulations/range_window.h"

namespace peaks {

class RangeLfo {
 public:
  RangeLfo() { }
  ~RangeLfo() { }

  void Init();
  void Process(const GateFlags* gate_flags, int16_t* out, size_t size);

  void Configure(uint16_t* parameter, ControlMode control_mode) {
    uint16_t shape, range, amount;
    if (control_mode == CONTROL_MODE_HALF) {
      shape = 0;  // sine
      range = parameter[1];
      amount = 65535;
    } else {
      shape = parameter[1];
      range = parameter[2];
      amount = parameter[3];
    }
    if (clocked_) {
      set_ratio(parameter[0]);
    } else {
      lfo_.set_rate(parameter[0]);
    }
    lfo_.set_shape_parameter_preset(shape);

    int32_t lo, hi;
    ComputeRangeWindow(range, &lo, &hi);
    center_ = (lo + hi) >> 1;
    half_span_ = ((hi - lo) >> 1) * static_cast<int32_t>(amount) >> 16;
  }

  inline void set_clocked(bool clocked) {
    clocked_ = clocked;
    lfo_.set_sync(clocked);
  }

 private:
  void set_ratio(uint16_t value);

  Lfo lfo_;
  bool clocked_;
  uint8_t divider_;
  uint8_t clock_count_;
  int32_t center_;
  int32_t half_span_;

  DISALLOW_COPY_AND_ASSIGN(RangeLfo);
};

}  // namespace peaks

#endif  // PEAKS_MODULATIONS_RANGE_LFO_H_
