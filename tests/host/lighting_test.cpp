#include <vector>
#include "check.h"
#include "../../firmware/DeskBuddy/lighting.h"
#include "../../firmware/DeskBuddy/profiles.h"
using namespace Hardware;

struct FakeGpio {
  static inline std::vector<std::pair<int, bool>> writes;
  static inline std::vector<int> outputs;
  static void output(int pin, bool level) { outputs.push_back(pin); writes.push_back({pin, level}); }
  static void write(int pin, bool level) { writes.push_back({pin, level}); }
  static void clear() { writes.clear(); outputs.clear(); }
};

// Copy of the 0.7 rule from render(), used as the compatibility oracle.
static int legacy(int preset, int colour, int heart, bool asleep, int f, uint32_t now) {
  bool h = preset ? preset == 1 || preset == 3 : heart && (f != 7 || now % 900 < 600);
  bool c = preset ? preset == 2 || preset == 3 : colour && (f != 1 || now % 1200 < 900);
  return asleep ? 0 : h + 2 * c;
}

int main() {
  for (int preset = 0; preset <= 4; ++preset)
    for (int bits = 0; bits < 4; ++bits)
      for (int face : {0, 1, 7})
        for (uint32_t now : {0u, 599u, 600u, 899u, 900u, 1199u})
          for (bool asleep : {false, true}) {
            LightState s{preset, bits >> 1, bits & 1, 0};
            CHECK(litMask(prototype, s, {asleep, face, now, false, false}) ==
                  legacy(preset, bits >> 1, bits & 1, asleep, face, now));
          }

  // Toggling matches the old touch picker: presets, with 4 meaning both off.
  LightState s{};
  s = withLight(prototype, s, 0, true);
  CHECK(s.preset == 1);
  s = withLight(prototype, s, 1, true);
  CHECK(s.preset == 3);
  s = withLight(prototype, s, 0, false);
  CHECK(s.preset == 2);
  s = withLight(prototype, s, 1, false);
  CHECK(s.preset == 4 && enabledMask(prototype, s) == 0);

  // Extra channels never disturb heart and colour, and the reverse.
  LightState m{3, 0, 0, 0};
  m = withLight(multi_light, m, 2, true);
  CHECK(m.preset == 3 && enabledMask(multi_light, m) == 0b0111);
  m = withLight(multi_light, m, 0, false);
  CHECK(enabledMask(multi_light, m) == 0b0110);
  m = withLight(multi_light, m, 9, true);  // out of range
  CHECK(enabledMask(multi_light, m) == 0b0110);
  m = withAll(multi_light, m, true);
  CHECK(enabledMask(multi_light, m) == 0b1111);
  CHECK(litMask(multi_light, m, {false, 0, 0, false, false}) == 0b0011);
  CHECK(litMask(multi_light, m, {false, 0, 0, true, false}) == 0b0111);
  CHECK(litMask(multi_light, m, {false, 0, 0, false, true}) == 0b1011);
  CHECK(litMask(multi_light, m, {true, 0, 0, true, true}) == 0);
  CHECK(enabledMask(multi_light, withAll(multi_light, m, false)) == 0);

  // No lights: stored legacy switches stay harmless and nothing is written.
  LightState on{3, 1, 1, 0xff};
  CHECK(enabledMask(minimal, on) == 0 && litMask(minimal, on, {}) == 0);
  LightBank<FakeGpio> none(minimal);
  none.begin();
  none.apply(0xff);
  CHECK(FakeGpio::writes.empty() && FakeGpio::outputs.empty());

  LightBank<FakeGpio> one(one_light);
  one.begin();
  one.apply(0xff);
  for (auto [pin, level] : FakeGpio::writes) CHECK(pin == 3);
  CHECK(one.lit == 1);

  // Active-low outputs start dark and only changes reach the pin.
  Profile low = one_light;
  low.lights[0].activeHigh = false;
  FakeGpio::clear();
  LightBank<FakeGpio> bank(low);
  bank.begin();
  CHECK(FakeGpio::writes.back() == std::pair(3, true));
  bank.apply(1);
  CHECK(FakeGpio::writes.back() == std::pair(3, false));
  size_t count = FakeGpio::writes.size();
  bank.apply(1);
  CHECK(FakeGpio::writes.size() == count);

  CHECK(lightIndex(multi_light, "focus") == 2);
  CHECK(lightIndex(multi_light, "nope") == -1 && lightIndex(minimal, "heart") == -1);
  return report("lighting");
}
