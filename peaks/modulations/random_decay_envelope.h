// Copyright 2026. MIT License, as the rest of Peaks / Dead Man's Catch.
//
// -----------------------------------------------------------------------------
//
// Random decay envelope: a trigger jumps (in ~0.5 ms) to a peak, then decays.
//   Knob 1 - Decay time (0.2 ms .. 8 s, same curve as the other envelopes).
//   Knob 2 - Decay randomisation: adds a random amount, up to a quarter of the
//            decay knob's travel, shrinking near the longest setting.
//   Knob 3 - Velocity: peak level, 0 V .. +8 V.
//   Knob 4 - Velocity variation: adds a random amount, up to 4 V, shrinking to
//            whatever room is left below 8 V.

#ifndef PEAKS_MODULATIONS_RANDOM_DECAY_ENVELOPE_H_
#define PEAKS_MODULATIONS_RANDOM_DECAY_ENVELOPE_H_

#include "stmlib/stmlib.h"

#include "peaks/gate_processor.h"

namespace peaks {

class RandomDecayEnvelope {
 public:
  RandomDecayEnvelope() { }
  ~RandomDecayEnvelope() { }

  void Init();
  void Process(const GateFlags* gate_flags, int16_t* out, size_t size);

  void Configure(uint16_t* parameter, ControlMode control_mode) {
    if (control_mode == CONTROL_MODE_HALF) {
      decay_ = parameter[0];
      decay_randomness_ = 0;
      velocity_ = parameter[1];
      velocity_randomness_ = 0;
    } else {
      decay_ = parameter[0];
      decay_randomness_ = parameter[1];
      velocity_ = parameter[2];
      velocity_randomness_ = parameter[3];
    }
  }

 private:
  uint16_t decay_;
  uint16_t decay_randomness_;
  uint16_t velocity_;
  uint16_t velocity_randomness_;

  // Values drawn at the last trigger.
  uint16_t time_;
  int16_t level_;

  uint8_t segment_;  // 0 = attack, 1 = decay, 2 = done.
  int16_t start_value_;
  int16_t value_;
  uint32_t phase_;
  uint32_t phase_increment_;

  DISALLOW_COPY_AND_ASSIGN(RandomDecayEnvelope);
};

}  // namespace peaks

#endif  // PEAKS_MODULATIONS_RANDOM_DECAY_ENVELOPE_H_
