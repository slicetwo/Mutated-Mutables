// Desktop test of the Dead Man's Catch (expanded) modes.
//
// Copyright 2026 Zelikovich. MIT license (same terms as the rest of Peaks /
// Dead Man's Catch; see the copyright notice in any peaks/*.cc file).
//
// Build from the repository root:
//   g++ -O1 -I. -o host_test peaks/tools/host_test.cc \
//     peaks/modulations/range_lfo.cc peaks/modulations/lfo.cc \
//     peaks/modulations/random_voltage.cc \
//     peaks/modulations/random_decay_envelope.cc peaks/resources.cc \
//     stmlib/utils/random.cc && ./host_test
// Host-side test of the new Pique modes: runs the real mode code with
// simulated knobs and triggers, and prints measurements in volts.
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <cmath>

#include "peaks/modulations/range_lfo.h"
#include "peaks/modulations/random_voltage.h"
#include "peaks/modulations/random_decay_envelope.h"

using namespace peaks;

static RangeLfo rlfo;
static RandomVoltage rv;
static RandomDecayEnvelope env;

const int kSr = 48000;
static double V(int v) { return v / 4096.0; }

template <typename T>
std::vector<int16_t> Run(T& m, int samples, int trig_every, int first_trig = 0) {
  std::vector<int16_t> out(samples);
  GateFlags f[4];
  int16_t o[4];
  for (int i = 0; i < samples; i += 4) {
    for (int k = 0; k < 4; ++k) {
      int n = i + k;
      bool rise = trig_every > 0 && n >= first_trig && (n - first_trig) % trig_every == 0;
      f[k] = rise ? (GATE_FLAG_RISING | GATE_FLAG_HIGH) : GATE_FLAG_LOW;
    }
    m.Process(f, o, 4);
    memcpy(&out[i], o, sizeof(o));
  }
  return out;
}

static int CountRisingMidCrossings(const std::vector<int16_t>& s, int from) {
  int lo = *std::min_element(s.begin() + from, s.end());
  int hi = *std::max_element(s.begin() + from, s.end());
  int mid = (lo + hi) / 2, n = 0;
  for (size_t i = from + 1; i < s.size(); ++i)
    if (s[i - 1] < mid && s[i] >= mid) ++n;
  return n;
}

int main() {
  // ---------------- Range LFO (free) ----------------
  printf("== Range LFO: window (sine, full attenuation) ==\n");
  rlfo.set_clocked(false);
  rlfo.Init();
  uint16_t ranges[] = {0, 16384, 32768, 40960, 49152, 65535};
  const char* names[] = {"fully L", "9:30", "noon", "1:15", "2:30", "fully R"};
  for (int r = 0; r < 6; ++r) {
    uint16_t p[4] = {40000, 0, ranges[r], 65535};
    rlfo.Configure(p, CONTROL_MODE_FULL);
    auto s = Run(rlfo, kSr * 4, 0);
    printf("  range %-8s min %+6.2f V  max %+6.2f V\n", names[r],
           V(*std::min_element(s.begin() + kSr, s.end())),
           V(*std::max_element(s.begin() + kSr, s.end())));
  }
  printf("== Range LFO: attenuation, range fully R (0..8 V) ==\n");
  uint16_t att[] = {0, 32768, 65535};
  for (int a = 0; a < 3; ++a) {
    uint16_t p[4] = {40000, 0, 65535, att[a]};
    rlfo.Configure(p, CONTROL_MODE_FULL);
    auto s = Run(rlfo, kSr * 4, 0);
    printf("  atten %5d  min %+5.2f V  max %+5.2f V\n", att[a],
           V(*std::min_element(s.begin() + kSr, s.end())),
           V(*std::max_element(s.begin() + kSr, s.end())));
  }
  printf("== Range LFO (reset): trigger restarts the cycle ==\n");
  {
    uint16_t p[4] = {20000, 0, 32768, 65535};  // slow sine
    rlfo.Configure(p, CONTROL_MODE_FULL);
    Run(rlfo, kSr, 0);
    GateFlags f[4] = {GATE_FLAG_RISING | GATE_FLAG_HIGH, 0, 0, 0};
    int16_t o[4];
    rlfo.Process(f, o, 4);
    printf("  output right after trigger: %+5.2f V (sine starts at centre = 0 V)\n", V(o[0]));
  }

  // ---------------- Range LFO (clocked) ----------------
  printf("== Range LFO (clocked): 2 Hz clock (every 24000 samples), 8 s ==\n");
  const char* ratio_names[] = {"/4", "/3", "/2", "x1", "x2", "x3", "x4"};
  for (int i = 0; i < 7; ++i) {
    rlfo.set_clocked(true);
    rlfo.Init();
    uint16_t knob = (uint16_t)((i * 65536 + 32768) / 7);
    uint16_t p[4] = {knob, 0, 32768, 65535};
    rlfo.Configure(p, CONTROL_MODE_FULL);
    auto s = Run(rlfo, kSr * 12, 24000, 100);
    int cycles = CountRisingMidCrossings(s, kSr * 4);  // last 8 s
    printf("  ratio %-3s  cycles in 8 s: %2d  (expected %4.1f)\n", ratio_names[i],
           cycles, 16.0 * (i < 3 ? 1.0 / (4 - i) : (i - 2)));
  }

  // ---------------- Random voltage ----------------
  printf("== Random: distribution (range fully R = 0..8 V, bias noon, stepped) ==\n");
  struct { uint16_t s; const char* n; } sp[] = {
    {0, "fully L"}, {9830, "9:00"}, {19661, "10:00"}, {26214, "11:00"},
    {32768, "noon"}, {40960, "1:15"}, {49152, "2:30"}, {65535, "fully R"}};
  for (auto& x : sp) {
    rv.Init();
    uint16_t p[4] = {65535, x.s, 32768, 65535};  // Steps fully CW = stepped
    rv.Configure(p, CONTROL_MODE_FULL);
    auto s = Run(rv, 2000 * 64, 64, 1);
    int h[8] = {0};
    double mn = 99, mx = -99;
    for (int k = 0; k < 2000; ++k) {
      double v = V(s[k * 64 + 32]);
      mn = std::min(mn, v); mx = std::max(mx, v);
      int b = std::min(7, std::max(0, (int)(v)));
      h[b]++;
    }
    printf("  spread %-8s %5.2f..%5.2f V  hist(1V bins):", x.n, mn, mx);
    for (int b = 0; b < 8; ++b) printf(" %4d", h[b]);
    printf("\n");
  }
  printf("== Random: bias (spread 10:00 bell, range fully R) mean voltage ==\n");
  uint16_t biases[] = {0, 32768, 65535};
  for (uint16_t b : biases) {
    rv.Init();
    uint16_t p[4] = {65535, 19661, b, 65535};  // Steps fully CW = stepped
    rv.Configure(p, CONTROL_MODE_FULL);
    auto s = Run(rv, 2000 * 64, 64, 1);
    double sum = 0;
    for (int k = 0; k < 2000; ++k) sum += V(s[k * 64 + 32]);
    printf("  bias %5d  mean %.2f V\n", b, sum / 2000);
  }
  printf("== Random: steps (glide), 4 Hz triggers ==\n");
  uint16_t steps[] = {65535, 32768, 0};
  for (uint16_t st : steps) {
    rv.Init();
    uint16_t p[4] = {st, 65535, 32768, 32768};
    rv.Configure(p, CONTROL_MODE_FULL);
    auto s = Run(rv, kSr * 4, 12000, 1);
    int maxjump = 0;
    for (int i = kSr + 1; i < kSr * 4; ++i) maxjump = std::max(maxjump, std::abs(s[i] - s[i - 1]));
    printf("  steps %5d  largest sample-to-sample jump %.3f V\n", st, V(maxjump));
  }

  // ---------------- Random decay envelope ----------------
  printf("== Random decay envelope: peaks over 1000 triggers ==\n");
  struct { uint16_t vel, var; const char* n; } vc[] = {
    {16384, 0, "vel 2V, var 0"}, {16384, 65535, "vel 2V, var full"},
    {16384, 32768, "vel 2V, var noon"}, {57344, 65535, "vel 7V, var full"},
    {65535, 65535, "vel 8V, var full"}};
  for (auto& c : vc) {
    env.Init();
    uint16_t p[4] = {20000, 0, c.vel, c.var};
    env.Configure(p, CONTROL_MODE_FULL);
    auto s = Run(env, 1000 * 2400, 2400, 1);
    double mn = 99, mx = -99;
    for (int k = 0; k < 1000; ++k) {
      int pk = *std::max_element(s.begin() + k * 2400 + 1, s.begin() + k * 2400 + 200);
      mn = std::min(mn, V(pk)); mx = std::max(mx, V(pk));
    }
    printf("  %-18s peaks %.2f .. %.2f V\n", c.n, mn, mx);
  }
  printf("== Random decay envelope: attack time and decay times ==\n");
  {
    env.Init();
    uint16_t p[4] = {32768, 0, 65535, 0};
    env.Configure(p, CONTROL_MODE_FULL);
    auto s = Run(env, kSr * 10, kSr * 10, 1);
    int peak_at = std::max_element(s.begin(), s.end()) - s.begin();
    int below = peak_at;
    while (below < (int)s.size() && s[below] > 32767 * 0.1) ++below;
    printf("  attack reaches peak after %.2f ms; decay (noon) to 10%% in %.0f ms\n",
           peak_at * 1000.0 / kSr, (below - peak_at) * 1000.0 / kSr);
    for (uint16_t dr : {(uint16_t)0, (uint16_t)65535}) {
      env.Init();
      uint16_t q[4] = {32768, dr, 65535, 0};
      env.Configure(q, CONTROL_MODE_FULL);
      double mn = 1e9, mx = 0;
      for (int k = 0; k < 200; ++k) {
        auto t = Run(env, kSr * 3, kSr * 3, 1);
        int pk = std::max_element(t.begin(), t.end()) - t.begin();
        int b = pk;
        while (b < (int)t.size() && t[b] > t[pk] * 0.1) ++b;
        double ms = (b - pk) * 1000.0 / kSr;
        mn = std::min(mn, ms); mx = std::max(mx, ms);
      }
      printf("  decay noon, randomisation %5d: decay-to-10%% ranges %.0f .. %.0f ms\n", dr, mn, mx);
    }
  }
  return 0;
}
