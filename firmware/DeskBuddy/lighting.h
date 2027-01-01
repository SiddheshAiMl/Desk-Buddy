#pragma once
#include "hardware.h"
// Maps saved switches and current events to any number of light channels.
namespace Hardware {
// The first heart and ambient channels keep the 0.7 switches (V1, V2, V38), so
// saved settings, Blynk and older apps still work. Others use one bit each.
struct LightState {
  int preset = 0, colour = 0, heart = 0;
  uint8_t extra = 0;
};
struct LightScene {
  bool asleep = false;
  int face = 0;
  uint32_t now = 0;
  bool focusing = false, alerting = false;
};
constexpr int legacyBit(const Profile &p, int ch) {
  return ch == firstLight(p, Role::Heart) ? 1 : ch == firstLight(p, Role::Ambient) ? 2 : 0;
}
constexpr int legacyBits(const LightState &s) {
  return s.preset ? s.preset & 3 : (s.heart ? 1 : 0) | (s.colour ? 2 : 0);
}
constexpr uint8_t enabledMask(const Profile &p, const LightState &s) {
  uint8_t mask = 0;
  for (int i = 0; i < lightCount(p); ++i) {
    int bit = legacyBit(p, i);
    if (bit ? legacyBits(s) & bit : s.extra >> i & 1) mask |= 1 << i;
  }
  return mask;
}
constexpr LightState withLight(const Profile &p, LightState s, int ch, bool on) {
  if (ch < 0 || ch >= lightCount(p)) return s;
  if (int bit = legacyBit(p, ch)) {
    int bits = on ? legacyBits(s) | bit : legacyBits(s) & ~bit;
    s.preset = bits ? bits : 4;
  } else {
    s.extra = on ? s.extra | 1 << ch : s.extra & ~(1 << ch);
  }
  return s;
}
constexpr LightState withAll(const Profile &p, LightState s, bool on) {
  for (int i = 0; i < lightCount(p); ++i) s = withLight(p, s, i, on);
  return s;
}
constexpr uint8_t litMask(const Profile &p, const LightState &s, const LightScene &scene) {
  if (scene.asleep) return 0;
  uint8_t mask = enabledMask(p, s);
  for (int i = 0; i < lightCount(p); ++i) {
    bool on = true;
    switch (p.lights[i].role) {
      // Individual switches wink along with a face. Presets stay steady.
      case Role::Heart: on = s.preset || scene.face != 7 || scene.now % 900 < 600; break;
      case Role::Ambient: on = s.preset || scene.face != 1 || scene.now % 1200 < 900; break;
      case Role::Focus: on = scene.focusing; break;
      case Role::Notification: on = scene.alerting; break;
      default: break;
    }
    if (!on) mask &= ~(1 << i);
  }
  return mask;
}

// The only code that drives light pins. It can only reach configured channels.
template <class Gpio>
struct LightBank {
  const Profile &profile;
  uint8_t lit = 0;
  explicit constexpr LightBank(const Profile &p) : profile(p) {}
  void begin() {
    for (int i = 0; i < lightCount(profile); ++i)
      Gpio::output(profile.lights[i].pin, !profile.lights[i].activeHigh);
  }
  void apply(uint8_t mask) {
    for (int i = 0; i < lightCount(profile); ++i) {
      bool on = mask >> i & 1;
      if (on == bool(lit >> i & 1)) continue;
      lit ^= 1 << i;
      Gpio::write(profile.lights[i].pin, on == profile.lights[i].activeHigh);
    }
  }
};
}  // namespace Hardware
