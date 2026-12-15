#ifndef EQUALIZER_LEVELS_H
#define EQUALIZER_LEVELS_H

#include <math.h>

class EqualizerLevels {
 public:
  void reset() { peak = 0.25f; }

  void advance(float dt, const float bands[8]) {
    peak = fmaxf(0.25f, peak * expf(-fmaxf(0.0f, fminf(dt, 0.1f)) / 3.0f));
    for (unsigned i = 0; i < 8; ++i) peak = fmaxf(peak, bands[i]);
  }

  float map(float value) const {
    // Input already has a power curve; retain quiet detail while expanding peaks.
    return powf(fmaxf(0.0f, fminf(1.0f, value / peak)), 1.6f);
  }

 private:
  float peak = 0.25f;
};

#endif
