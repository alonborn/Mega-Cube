#include <assert.h>
#include <stdio.h>
#include "space/EqualizerBeatEffects.h"
#include "space/EqualizerLevels.h"

static void frame(LiveMusicInput& music, unsigned sequence, uint32_t now) {
  char hex[25];
  snprintf(hex, sizeof(hex), "%02XFFFF%02XFFFFFFFFFFFFFFFF", sequence, sequence);
  assert(music.accept(hex, now));
  music.advance(0.01f, now);
}

int main() {
  EqualizerLevels levels;
  float bands[8] = {0.5f};
  levels.advance(0.01f, bands);
  assert(levels.map(0.5f) == 1.0f);
  assert(levels.map(0.25f) < 0.34f);
  assert(levels.map(0.0f) == 0.0f);
  assert(levels.map(1.0f) == 1.0f);
  for (unsigned i = 0; i < 8; ++i) bands[i] = 0;
  for (unsigned i = 0; i < 1000; ++i) levels.advance(0.01f, bands);
  assert(levels.map(0.01f) < 0.01f);
  levels.reset();
  assert(levels.map(0.25f) == 1.0f);
  LiveMusicInput music;
  EqualizerBeatEffects effects;
  for (unsigned i = 0; i <= 9; ++i) {
    frame(music, i, i * 500);
    effects.advance(0.01f, music);
  }
  assert(music.rhythmStable && music.rhythmPulses == 1);
  assert(effects.pulses[0].age == 0.0f);
  assert(effects.pulses[0].light(0, 0) > 0.0f);
  assert(effects.pulses[0].light(15, 0) == 0.0f);
  effects.advance(0.1f, music);
  assert(effects.pulses[0].age > 0.09f);
  const auto& wave = effects.pulses[0];
  assert(wave.light(wave.progress() * 17.0f, 0) > 0.0f);
  assert(wave.light(0, 0) == 0.0f);
  for (unsigned i = 10; i <= 13; ++i) {
    frame(music, i, i * 500);
    effects.advance(0.01f, music);
  }
  const auto ring = effects.pulses[1];
  assert(ring.ring);
  assert(ring.light(7.5f, 0) > 0.0f);
  assert(ring.light(0, 0) == 0.0f);
  auto moving = ring;
  moving.age = moving.duration * 0.5f;
  assert(moving.light(7.5f, 5.75f) > 0.0f);
  assert(moving.light(7.5f, 0) == 0.0f);
  moving.age = moving.duration;
  assert(moving.light(7.5f, 11.5f) == 0.0f);
  for (uint8_t axis = 0; axis < 3; ++axis) {
    moving = ring;
    moving.axis = axis;
    moving.age = moving.duration * 0.25f;
    float point[3] = {7.5f, 7.5f, 7.5f};
    point[(axis + 1) % 3] += 11.5f * 0.25f;
    assert(moving.lightAt(point[0], point[1], point[2]) > 0.0f);
    point[axis] += 3.0f;
    assert(moving.lightAt(point[0], point[1], point[2]) == 0.0f);
    moving.inward = true;
    assert(moving.light(7.5f, 7.875f) > 0.0f);
    assert(moving.light(7.5f, 0.0f) == 0.0f);
    moving.age = moving.duration * 0.9f;
    assert(moving.light(7.5f, 1.05f) > 0.0f);
    assert(moving.light(7.5f, 7.875f) == 0.0f);
  }
  const uint32_t pulses = music.rhythmPulses;
  frame(music, 14, 7000);
  assert(music.rhythmPulses == pulses + 1);
  frame(music, 15, 7030);
  assert(music.rhythmPulses == pulses + 1);
  char steady[25];
  snprintf(steady, sizeof(steady), "10FFFF0FFFFFFFFFFFFFFFFF");
  assert(music.accept(steady, 7480));
  music.advance(0.01f, 7500);
  assert(music.rhythmPulses == pulses + 2);
  frame(music, 17, 7530);
  assert(music.rhythmPulses == pulses + 2);
  music.level = 0;
  effects.reset();
  effects.advance(0.01f, music);
  for (const auto& pulse : effects.pulses) assert(pulse.strength == 0);
  music.reset();
  assert(music.rhythmPulses == 0);
  puts("Equalizer beat effects passed");
}
