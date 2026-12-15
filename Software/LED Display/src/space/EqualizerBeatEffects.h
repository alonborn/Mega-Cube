#ifndef EQUALIZER_BEAT_EFFECTS_H
#define EQUALIZER_BEAT_EFFECTS_H

#include "core/LiveMusic.h"

class EqualizerBeatEffects {
 public:
  struct Pulse {
    float age = 1.0f;
    float duration = 0.4f;
    float strength = 0.0f;
    uint8_t hue = 0;
    bool ring = false;
    uint8_t axis = 1;
    bool inward = false;

    float progress() const { return age / duration; }
    float light(float y, float radius) const {
      const float t = progress();
      if (t >= 1.0f) return 0.0f;
      const float distance = ring ? fabsf(radius - (inward ? (1.0f - t) * 10.5f : t * 11.5f))
                                  : fabsf(y - t * 17.0f);
      const float shape = fmaxf(0.0f, 1.0f - distance / 1.4f);
      const float plane = ring ? fmaxf(0.0f, 1.0f - fabsf(y - 7.5f) / 2.5f) : 1.0f;
      return strength * shape * plane * (1.0f - t * t);
    }

    float lightAt(float x, float y, float z) const {
      if (!ring) return light(y, 0.0f);
      const float normal = axis == 0 ? x : (axis == 1 ? y : z);
      const float a = (axis == 0 ? y : x) - 7.5f;
      const float b = (axis == 2 ? y : z) - 7.5f;
      return light(normal, sqrtf(a * a + b * b));
    }
  };

  Pulse pulses[3];

  void reset() { *this = EqualizerBeatEffects(); }

  void advance(float dt, const LiveMusicInput& music) {
    dt = fmaxf(0.0f, fminf(dt, 0.1f));
    for (auto& pulse : pulses) pulse.age += dt;
    if (music.rhythmPulses == lastPulse) return;
    lastPulse = music.rhythmPulses;
    if (!music.rhythmStable || music.level < 0.025f) return;
    Pulse& pulse = pulses[nextSlot];
    nextSlot = (nextSlot + 1) % 3;
    pulse.age = 0.0f;
    pulse.duration = fmaxf(0.24f, fminf(0.48f, 48.0f / music.tempoBpm()));
    pulse.strength = fminf(0.85f, 0.12f + music.level * 0.65f);
    pulse.hue = static_cast<uint8_t>(count * 71);
    pulse.ring = (count / 4) % 2 != 0;
    if (pulse.ring) {
      pulse.axis = (ringCount + 1) % 3;
      pulse.inward = ringCount % 2 != 0;
      ++ringCount;
    }
    ++count;
  }

 private:
  uint32_t lastPulse = 0;
  uint32_t count = 0;
  uint32_t ringCount = 0;
  uint8_t nextSlot = 0;
};

#endif
